import tempfile
import unittest
import zipfile
from pathlib import Path

from mobile_release import APP_ID, REQUIRED, release_notes, verify_apk, version_metadata


class MobileReleaseTest(unittest.TestCase):
    def test_release_sequence(self):
        self.assertEqual(version_metadata("v0.1.0-rc.1", 19), ("0.1.0-rc.1", 20, "rc"))
        self.assertEqual(version_metadata("v0.1.0", 20), ("0.1.0", 21, "stable"))
        self.assertEqual(version_metadata("", 21), ("0.0.0-dev.21", 1, "dev"))

    def test_invalid_versions(self):
        for tag in ("0.1.0", "v01.1.0", "v0.1.0-rc.0", "v0.1.0-rc.01", "v0.1.0-beta.1", "v0.1"):
            with self.subTest(tag=tag), self.assertRaises(ValueError):
                version_metadata(tag, 1)
        with self.assertRaises(ValueError):
            version_metadata("v0.1.0", 2_100_000_000)

    def test_notes_are_mobile_specific(self):
        changelog = "# Changelog\n\n## Mobile [0.1.0]\n\nTouch changes\n\n## [0.3.0]\n\nUpstream"
        self.assertEqual(release_notes(changelog, "v0.1.0-rc.2"), "Touch changes")
        with self.assertRaises(ValueError):
            release_notes(changelog, "v0.3.0")

    def test_apk_verification(self):
        badging = (
            f"package: name='{APP_ID}' versionCode='42' versionName='0.1.0'\n"
            "application-label:'Silent Heritage Extended'\n"
        )
        with tempfile.TemporaryDirectory() as tmp:
            apk = Path(tmp) / "test.apk"
            with zipfile.ZipFile(apk, "w") as archive:
                for entry in REQUIRED | {"res/mipmap-hdpi/ic_launcher.png"}:
                    archive.writestr(entry, b"")
            verify_apk(apk, badging, "0.1.0", 42)
            with self.assertRaisesRegex(ValueError, "metadata"):
                verify_apk(apk, badging, "0.1.0", 43)
            with zipfile.ZipFile(apk, "a") as archive:
                archive.writestr("assets/bundle/SH.EXE", b"")
            with self.assertRaisesRegex(ValueError, "Unexpected APK entry"):
                verify_apk(apk, badging, "0.1.0", 42)


if __name__ == "__main__":
    unittest.main()
