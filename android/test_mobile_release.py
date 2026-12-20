import tempfile
import unittest
import zipfile
from pathlib import Path

from mobile_release import APP_ID, REQUIRED, release_notes, verify_apk, version_metadata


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
        self.assertEqual(version_metadata("", 22), ("0.0.0-dev.22", 1, "dev"))

    def test_codes_follow_run_numbers_and_reruns_keep_their_code(self):
        stable = version_metadata("v1.0.0", 20)
        late_rc = version_metadata("v1.0.0-rc.2", 21)
        self.assertGreater(late_rc[1], stable[1])
        self.assertEqual(version_metadata("v1.0.0", 20), stable)
        self.assertGreater(version_metadata("v1.0.0", 22)[1], stable[1])

    def test_invalid_versions(self):
        for tag in ("1.0.0", "v01.0.0", "v1.0.0-rc.0", "v1.0.0-rc.01", "v1.0.0-beta.1", "v1.0"):
            with self.subTest(tag=tag), self.assertRaises(ValueError):
                version_metadata(tag, 1)
        with self.assertRaises(ValueError):
            version_metadata("v1.0.0", 2_100_000_000)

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
            with zipfile.ZipFile(apk, "a") as archive:
                archive.writestr("assets/bundle/SH.EXE", b"")
            with self.assertRaisesRegex(ValueError, "Unexpected APK entry"):
                verify_apk(apk, badging, "0.9.0", 42)


if __name__ == "__main__":
    unittest.main()
