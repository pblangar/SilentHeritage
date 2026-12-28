import tempfile
import unittest
import zipfile
from pathlib import Path

from mobile_release import (
    APP_ID, REQUIRED, check_code, release_notes, verify_apk, verify_certificate, version_metadata,
)


class MobileReleaseTest(unittest.TestCase):
    def test_release_sequence(self):
        for tag, run, channel in [
            ("v0.9.0", 18, "stable"),
            ("v1.0.0-rc.1", 19, "rc"),
            ("v1.0.0-rc.2", 20, "rc"),
            ("v1.0.0", 21, "stable"),
            ("v1.1.0", 23, "stable"),
        ]:
            with self.subTest(tag=tag):
                self.assertEqual(version_metadata(tag, run), (tag[1:], run + 1, channel))
        self.assertEqual(version_metadata("", 22), ("1.0.0-dev.22", 1, "dev"))
        self.assertEqual(version_metadata("", 22, "1.1.0", True), ("1.1.0-dev.22", 23, "dev"))
        self.assertEqual(version_metadata("", 23, "1.1.0", True), ("1.1.0-dev.23", 24, "dev"))

    def test_codes_follow_run_numbers_and_reruns_keep_their_code(self):
        stable = version_metadata("v1.0.0", 20)
        late_rc = version_metadata("v1.0.0-rc.2", 21)
        self.assertGreater(late_rc[1], stable[1])
        self.assertEqual(version_metadata("v1.0.0", 20), stable)
        self.assertGreater(version_metadata("v1.0.0", 22)[1], stable[1])

    def test_version_floor_across_channels_and_attempts(self):
        deployments = [
            {"task": "mobile-android-version", "payload": '{"versionCode": 30}'},
            {"task": "mobile-android-version", "payload": {"versionCode": 35}},
        ]
        releases = [{"body": "Release notes\n<!-- mobile-version-code: 38 -->"}]
        for code in (1, 30, 34, 35, 38, 2_100_000_001):
            with self.subTest(code=code), self.assertRaises(ValueError):
                check_code(code, deployments, releases)
        check_code(39, deployments, releases)
        with self.assertRaises(ValueError):
            check_code(39, [{"task": "mobile-android-version", "payload": {}}], releases)

    def test_certificate_identity_requires_one_matching_signer(self):
        sha = "12" * 32
        report = f"Signer #1 certificate SHA-256 digest: {sha}\n"
        verify_certificate(report, ":".join(["12"] * 32))
        for actual, expected in ((report, "34" * 32), ("", sha), (report + report, sha), (report, "")):
            with self.subTest(actual=actual, expected=expected), self.assertRaises(ValueError):
                verify_certificate(actual, expected)

    def test_pr_workflow_has_no_signing_secret_and_uses_a_separate_job(self):
        workflows = Path(__file__).resolve().parents[1] / ".github" / "workflows"
        build = (workflows / "build-extended-apk.yml").read_text()
        pr_workflow, protected = build.split("\n  sign-installable:\n", 1)
        self.assertIn("  pull_request:", pr_workflow)
        self.assertNotIn("secrets.ANDROID_", pr_workflow)
        self.assertNotIn("environment:", pr_workflow)
        self.assertNotIn("pull_request_target", build)
        self.assertIn("environment: mobile-release", protected)
        self.assertIn("github.event_name == 'workflow_dispatch'", protected)
        self.assertIn("github.ref == 'refs/heads/main'", protected)
        self.assertIn("ref: ${{ github.sha }}", protected)
        self.assertNotIn("android/build_apk.sh", protected)
        bootstrap = (workflows / "bootstrap-mobile-signing.yml").read_text()
        self.assertNotIn("pull_request", bootstrap)
        self.assertIn("environment: mobile-key-setup", bootstrap)
        self.assertIn("github.ref == 'refs/heads/main'", bootstrap)

    def test_invalid_versions(self):
        for tag in ("1.0.0", "v01.0.0", "v1.0.0-rc.0", "v1.0.0-rc.01", "v1.0.0-beta.1", "v1.0"):
            with self.subTest(tag=tag), self.assertRaises(ValueError):
                version_metadata(tag, 1)
        with self.assertRaises(ValueError):
            version_metadata("v1.0.0", 2_100_000_000)
        for target in ("v1.0.0", "1.1.0-rc.1", "1.01.0", "1.0"):
            with self.subTest(target=target), self.assertRaises(ValueError):
                version_metadata("", 1, target, True)

    def test_notes_are_mobile_specific(self):
        changelog = (
            "# Changelog\n\n## Mobile [0.9.0]\n\nTouch changes\n\n"
            "## Mobile [1.0.0]\n\nNavigation Panel V1\n\n## [0.3.0]\n\nUpstream"
        )
        self.assertEqual(release_notes(changelog, "v0.9.0"), "Touch changes")
        self.assertEqual(release_notes(changelog, "v1.0.0-rc.2"), "Navigation Panel V1")
        with self.assertRaises(ValueError):
            release_notes(changelog, "v0.3.0")

    def test_apk_verification(self):
        badging = (
            f"package: name='{APP_ID}' versionCode='42' versionName='0.9.0'\n"
            "application-label:'Silent Heritage Extended'\n"
        )
        with tempfile.TemporaryDirectory() as tmp:
            apk = Path(tmp) / "test.apk"
            with zipfile.ZipFile(apk, "w") as archive:
                for entry in REQUIRED | {"res/mipmap-hdpi/ic_launcher.png"}:
                    archive.writestr(entry, b"")
            verify_apk(apk, badging, "0.9.0", 42)
            with self.assertRaisesRegex(ValueError, "metadata"):
                verify_apk(apk, badging, "0.9.0", 43)
            with self.assertRaisesRegex(ValueError, "metadata"):
                verify_apk(apk, badging.replace(APP_ID, "wrong.package"), "0.9.0", 42)
            with zipfile.ZipFile(apk, "a") as archive:
                archive.writestr("assets/bundle/SH.EXE", b"")
            with self.assertRaisesRegex(ValueError, "Unexpected APK entry"):
                verify_apk(apk, badging, "0.9.0", 42)


if __name__ == "__main__":
    unittest.main()
