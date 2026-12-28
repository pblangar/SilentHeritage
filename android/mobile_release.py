"""Version and package checks for the Mobile Extended workflow."""

import argparse
import json
import re
import sys
import zipfile
from pathlib import Path

APP_ID = "com.conningtower.silentheritage.extended"
NUMBER = r"(?:0|[1-9][0-9]*)"
TAG = re.compile(rf"v({NUMBER}\.{NUMBER}\.{NUMBER})(-rc\.[1-9][0-9]*)?")
ABIS = ("arm64-v8a", "x86_64")
REQUIRED = {
    "AndroidManifest.xml",
    "classes.dex",
    "resources.arsc",
    *(f"lib/{abi}/libmain.so" for abi in ABIS),
}


def version_metadata(tag, run_number, target="1.0.0", installable=False):
    if not 1 <= run_number < 2_100_000_000:
        raise ValueError("Invalid workflow run number for Android")
    if not tag:
        match = TAG.fullmatch(f"v{target}")
        if not match or match[2]:
            raise ValueError("Expected a dev target MAJOR.MINOR.PATCH")
        return f"{target}-dev.{run_number}", run_number + 1 if installable else 1, "dev"
    match = TAG.fullmatch(tag)
    if not match:
        raise ValueError("Expected vMAJOR.MINOR.PATCH or vMAJOR.MINOR.PATCH-rc.N (N >= 1)")
    return tag[1:], run_number + 1, "rc" if match[2] else "stable"


def check_code(code, deployments, releases):
    highest = 1  # Legacy debug builds are outside the persistent sequence.
    for deployment in deployments:
        if deployment["task"] != "mobile-android-version":
            raise ValueError("Unexpected deployment in Android version history")
        payload = deployment["payload"]
        if isinstance(payload, str):
            payload = json.loads(payload)
        previous = payload.get("versionCode") if isinstance(payload, dict) else None
        if type(previous) is not int or not 1 < previous <= 2_100_000_000:
            raise ValueError("Invalid Android version reservation")
        highest = max(highest, previous)
    for release in releases:
        markers = re.findall(r"^<!-- mobile-version-code: ([0-9]+) -->$", release["body"] or "", re.M)
        for marker in markers:
            highest = max(highest, int(marker))
    if not highest < code <= 2_100_000_000:
        raise ValueError(f"Android versionCode must exceed the recorded floor ({highest})")


def verify_certificate(report, expected):
    fingerprint = expected.replace(":", "").lower()
    signers = re.findall(r"^Signer #[0-9]+ certificate SHA-256 digest: ([0-9a-fA-F]+)$", report, re.M)
    if not re.fullmatch(r"[a-f0-9]{64}", fingerprint) or [s.lower() for s in signers] != [fingerprint]:
        raise ValueError("Expected exactly one signer with the configured SHA-256 certificate")


def release_notes(changelog, tag):
    match = TAG.fullmatch(tag)
    heading = f"## Mobile [{match[1]}]" if match else None
    if not heading:
        raise ValueError("Invalid release tag")
    sections = re.split(r"(?m)^(?=## )", changelog)
    for section in sections:
        if section.splitlines()[0:1] == [heading]:
            notes = section[len(heading):].strip()
            if notes:
                return notes
    raise ValueError(f"Missing release notes in CHANGELOG.md under {heading}")


def verify_apk(apk, badging, version, code):
    package = (
        f"package: name='{APP_ID}' versionCode='{code}' versionName='{version}'"
    )
    if not any(line == package or line.startswith(package + " ")
               for line in badging.splitlines()):
        raise ValueError("APK package ID or version differs from the requested metadata")
    if "application-label:'Silent Heritage Extended'" not in badging.splitlines():
        raise ValueError("Unexpected Android application name")

    with zipfile.ZipFile(apk) as archive:
        entries = archive.namelist()
        if len(entries) != len(set(entries)) or not REQUIRED <= set(entries):
            raise ValueError("Missing or duplicate APK entries")
        for entry in entries:
            if entry in REQUIRED:
                continue
            # aapt2 may shorten compiled resource paths. Heritage uses only
            # XML configuration and PNGs from the project launcher icon.
            if re.fullmatch(r"res/(?:[A-Za-z0-9_-]+/)?[A-Za-z0-9_-]+\.(?:png|xml)", entry):
                continue
            if apk.name.endswith("-debug.apk") and re.fullmatch(
                r"META-INF/(?:MANIFEST\.MF|ANDROIDD\.(?:RSA|SF))", entry
            ):
                continue
            raise ValueError(f"Unexpected APK entry: {entry}")
        if archive.testzip() is not None:
            raise ValueError("Corrupt APK archive")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)
    metadata = sub.add_parser("metadata")
    metadata.add_argument("tag")
    metadata.add_argument("run_number", type=int)
    metadata.add_argument("--target", default="1.0.0")
    metadata.add_argument("--installable", action="store_true")
    code_check = sub.add_parser("check-code")
    code_check.add_argument("code", type=int)
    code_check.add_argument("deployments", type=Path)
    code_check.add_argument("releases", type=Path)
    cert = sub.add_parser("cert")
    cert.add_argument("report", type=Path)
    cert.add_argument("fingerprint")
    notes = sub.add_parser("notes")
    notes.add_argument("tag")
    notes.add_argument("changelog", type=Path)
    verify = sub.add_parser("verify")
    verify.add_argument("apk", type=Path)
    verify.add_argument("badging", type=Path)
    verify.add_argument("version")
    verify.add_argument("code", type=int)
    args = parser.parse_args()
    try:
        if args.command == "metadata":
            version, code, channel = version_metadata(args.tag, args.run_number, args.target, args.installable)
            print(f"version={version}\ncode={code}\nchannel={channel}")
        elif args.command == "check-code":
            check_code(args.code, json.loads(args.deployments.read_text()), json.loads(args.releases.read_text()))
        elif args.command == "cert":
            verify_certificate(args.report.read_text(), args.fingerprint)
        elif args.command == "notes":
            print(release_notes(args.changelog.read_text(encoding="utf-8"), args.tag))
        else:
            verify_apk(args.apk, args.badging.read_text(encoding="utf-8"), args.version, args.code)
            print(f"Verified {APP_ID} {args.version} ({args.code}), both ABIs and APK contents")
    except (ValueError, OSError, zipfile.BadZipFile) as error:
        sys.exit(f"::error::{error}")


if __name__ == "__main__":
    main()
