# Releasing Silent Heritage Mobile

This procedure applies to Android Extended in `pblangar/SilentHeritage`.
Mobile versions form a separate Semantic Versioning series from Silent Heritage
upstream. The fork reserves `v*` release tags for Mobile. The inherited desktop
release and Homebrew jobs skip this fork.

## Development and merge governance

This process applies to every feature, fix, refactor and release for Android
Extended. The Samsung Galaxy S23 is the reference device. `main` holds
approved, integrated work. Use GitHub as the record for code, technical
decisions, versions and approvals. Keep the existing
[roadmap](ROADMAP.md), [changelog](CHANGELOG.md) and
[mobile backlog](https://github.com/pblangar/SilentHeritage/blob/docs/mobile-backlog/docs/mobile-backlog.md)
current as their contents change.

### Responsibilities

| Role | Responsibility |
| --- | --- |
| Codex | Inspect, propose, implement and test the change. Open the PR, address findings on the same branch and prepare release artifacts when authorized. |
| ChatGPT | Independently review the PR when the owner requests it. Assess the code and evidence, report findings and give a technical verdict. Review release evidence when requested. |
| Project owner | Set requirements and priorities, validate the experimental APK on the S23 when applicable, authorize merges, validate signed candidates and authorize publication. |

Codex works on a development branch. Direct changes to `main`, PR merges,
official tags and releases require explicit authorization from the owner.
Approval of a PR covers that PR. Authorization to prepare a candidate and
authorization to publish a stable release are separate decisions.

### From inspection to pull request

1. **Inspect and propose.** Check the current `main`, branches and open PRs.
   Read the relevant code and documentation, verify existing behavior, and
   identify what can be reused. Propose the scope, files, technical decisions,
   risks and tests before implementing.
2. **Implement on a branch.** Start from the updated `main` and use a descriptive
   name such as `feature/`, `fix/`, `chore/` or `docs/`. Keep commits clear,
   small and reversible. Stay within the authorized scope, preserve engine and
   save compatibility, justify new dependencies and obtain authorization
   before changing protected original assets. Record included release changes
   in `CHANGELOG.md` under `## Mobile [MAJOR.MINOR.PATCH]`, and update the
   roadmap and backlog when scope or status changes.
3. **Run tests.** Use the two official [Mobile CI](#mobile-ci) checks
   and add focused tests for the change. Use the Android Extended CI of this
   fork and keep the inherited desktop matrices out of its routine runs.
4. **Open a PR to `main`.** Include all of the following. Record pending checks
   and update the PR with their actual results.

   - Objective and scope.
   - Implementation summary.
   - Changed files.
   - Design decisions.
   - Risks and limitations.
   - Automated tests run.
   - Results and links for the official checks.
   - Experimental APK link when applicable.
   - Manual validation checklist, or why device testing does not apply.
   - Exact head commit SHA, matching the evidence being reviewed.

### Independent technical review and owner approval

At the owner's request, ChatGPT reviews the exact PR head independently of
implementation. Where relevant, examine architecture, maintainability, code
quality, reuse, event handling and interfaces, performance, stability,
security, compatibility, regression risk and test evidence. Record the SHA,
findings and one verdict in the PR.

| Verdict | Meaning |
| --- | --- |
| Technical approval | No blocking issues found. |
| Approval with observations | Recorded recommendations are non-blocking. |
| Changes requested | Blocking findings need correction before merge. |

This review is separate from GitHub Actions and does not replace a specialist
human audit. For requested changes, Codex updates the same branch and PR.
After any subsequent change, record the new SHA, recheck affected tests and
return the changed work for independent review. Renew any device validation
affected by the change.

For a merge, record all four conditions for the current PR head:

1. Both official checks pass.
2. The independent review has cleared blocking findings.
3. The owner accepts the functional validation on the S23 when the change
   affects the game. Record when device testing does not apply.
4. The owner explicitly authorizes merging that revision.

Avoid automatic merges. Check for conflicts and confirm the head still matches
the approved SHA just before merging. After integration verify that the
resulting tree on `main` matches the reviewed changes and both checks pass
again. Retain the PR, commit and CI links in GitHub.

## Mobile CI

On each pull request and push to `main` in this fork, two workflows run
with read-only repository access. Either can also be run manually.

| Check | Runner | Coverage |
| --- | --- | --- |
| `test (extended)` in `ci.yml` | Ubuntu 24.04 | Extended engine test suite on synthetic game data with ASan and UBSan. Tests that require original game data are skipped. |
| `android-extended` in `build-extended-apk.yml` | Ubuntu 24.04 | Release tooling tests, one Android Extended APK for arm64-v8a and x86_64, and verification of the manifest, archive contents, alignment and debug signature. Uploads the verified APK with license notices. |

`build-extended-apk.yml` is the only Android build path in this fork.
A push to a branch with an open PR triggers the APK through the PR event.
The push trigger applies only to `main`. With a release tag, explicitly
dispatch the workflow from `main` to prepare a signed draft using the
procedure below. Without a tag, a manual dispatch builds a test APK from a
feature branch before it has a PR. The signing job only runs on approved
release dispatches.

Keep both check names in any required status checks for `main`. Where branch
protection is not configured, a repository maintainer can require them in
**Settings → Rules → Rulesets** once GitHub has recorded successful runs.

In the original repository, the existing Classic and Extended test matrices and
the multiplatform packaging, release and Homebrew workflows retain their
routes. In this fork ordinary CI skips the desktop packages and uses the
Android Extended workflow for its single APK build.

## Versions

The validated touch baseline is `v0.9.0`. Navigation Panel V1 is the final
feature milestone before `v1.0.0` and enters testing in `v1.0.0-rc.1` and
later candidates. Promote the accepted candidate after validation on the
Galaxy S23. New visual and functional changes belong in `v1.1.0` and later.

- Stable versions use `MAJOR.MINOR.PATCH`. Candidates use
  `MAJOR.MINOR.PATCH-rc.N`, starting at `rc.1`. Annotated Git tags add a
  leading `v`. The APK's `versionName` matches the tag without the `v`.
- The signed baseline, RCs and stable releases share one Android code
  sequence in `build-extended-apk.yml`. Each new workflow execution uses
  `github.run_number + 1`. The offset puts official builds above experimental
  code `1`. For example, runs 18, 19, 20 and 21 can produce `0.9.0`,
  `1.0.0-rc.1`, `1.0.0-rc.2` and `1.0.0` with codes 19, 20, 21 and 22.
  Gaps from feature builds are harmless. Android accepts successive official
  APKs as updates when the package ID and signing certificate match and the
  new code exceeds the code installed on the device.
- Codes follow dispatch order. Neither SemVer order nor completion time
  changes an assigned code. Dispatch and distribute signed builds in
  intended upgrade order. The draft job refuses a code at or below the
  highest code recorded in existing Mobile releases and drafts. Keep the
  notes' `mobile-version-code` marker and preserve the release records.
  If a higher code has already gone to a tester, use a new, approved version
  and a fresh run for a higher-code successor. Check for any APK distributed
  outside the release workflow, because the draft job cannot see it.
- GitHub's **Re-run jobs** retains the original SHA, run number and code.
  This can recover a failed build before the draft exists and while its code
  still exceeds the recorded maximum. A new dispatch gives a new run number
  and code. Use the existing APK when its draft or release already exists.
  The workflow refuses to replace it, even on a fresh dispatch. If the APK
  needs a replacement, use the next RC or patch tag with its own notes.
  Keep the workflow file and history. Before moving it to a new workflow or
  repository, preserve the code floor above all builds already installed.
  The workflow caps codes at 2,100,000,000.
- Feature runs use `0.0.0-dev.<run number>` and code `1` with an ephemeral
  debug key. They are outside the RC/stable update sequence. Run
  `gh workflow run build-extended-apk.yml --ref <branch>` to build any branch
  containing the workflow. Open a PR to get the automatic APK and Ubuntu
  checks on each revision.

## Android signing and migration

The app keeps the name **Silent Heritage Extended**, the existing launcher
icon and application ID `com.conningtower.silentheritage.extended`. Android
also checks the signing certificate when installing an update.

### Configure signing in GitHub Actions

The repository maintainer performs these steps before the first signed baseline
or candidate. Use a local computer and work outside the repository checkout.

1. If a valid persistent key already signs the intended install base, use
   that same key with the owner's authorization. Otherwise create a dedicated
   PKCS12 keystore locally. Choose a strong password when `keytool` prompts.
   Keep the keystore and its password backed up securely in separate storage.

       umask 077
       keytool -genkeypair -storetype PKCS12 -keystore silent-heritage-mobile.p12 \
         -alias silent-heritage-mobile -keyalg RSA -keysize 4096 -validity 18250 \
         -dname "CN=Silent Heritage Mobile Android Release"
       keytool -list -v -storetype PKCS12 -keystore silent-heritage-mobile.p12 \
         -alias silent-heritage-mobile

   Record the public certificate's `SHA256` fingerprint. Keep the private
   keystore, its Base64 encoding and the passwords out of commits, comments,
   chat, build artifacts and logs. A Base64-encoded keystore is still secret.

2. Open **pblangar/SilentHeritage → Settings → Environments → New environment**.
   Name it exactly `mobile-release`. Under **Deployment branches and tags**
   choose **Selected branches and tags**, and add a rule of type **Branch**
   with pattern `main`. Release runs are dispatched from `main`. Under
   **Deployment protection rules**, add **Required reviewers** and select
   the maintainer or release reviewer. If a second person will approve,
   enable **Prevent self-review**. Save the settings.
3. On the same environment page, add the following entries using
   **Environment secrets** and **Environment variables**.

   | Name | Store | Value |
   | --- | --- | --- |
   | `ANDROID_KEYSTORE_BASE64` | Secret | Base64-encoded PKCS12 keystore |
   | `ANDROID_KEY_ALIAS` | Secret | The alias used above, or the alias of the existing signing key |
   | `ANDROID_KEYSTORE_PASSWORD` | Secret | PKCS12 keystore password |
   | `ANDROID_KEY_PASSWORD` | Optional secret | Key password only if it differs from the keystore password |
   | `ANDROID_CERT_SHA256` | Variable | SHA-256 certificate fingerprint as 64 hex digits, with or without colons |

   To set the keystore secret without displaying the Base64 text, run this
   from the local directory containing the keystore, with GitHub CLI signed
   in as a repository maintainer. A PKCS12 keystore normally uses the same
   password for the key and store.

       openssl base64 -A -in silent-heritage-mobile.p12 |
         gh secret set ANDROID_KEYSTORE_BASE64 --env mobile-release --repo pblangar/SilentHeritage

4. After authorization to prepare a signed draft, approve the
   `mobile-release` deployment on that Actions run. The signing job uses
   `android/sign_apk.sh`, checks the configured certificate fingerprint
   and creates a draft. On your computer, use
   `apksigner verify --print-certs path/to/Mobile.apk` to compare the
   signed APK's fingerprint with the one recorded in step 1 and with the
   previous official APK. Keep using that key for the baseline, RCs and stable
   releases. The feature-branch build job has no signing credentials.

### Preserve saves before migrating an experimental APK

Actions generated an ephemeral debug certificate on each old build. The same
certificate is required to upgrade that installation in place. If it differs
from the official key, Android requires an uninstall and clean install, which
deletes the app's private data, including any locally imported game data.

1. While the experimental app is still installed, use **SAVE MISSION** or
   **SAVE CAREER** as appropriate and confirm you can load the manual save.
   Keep the original Silent Hunter install files separately for reimport.
2. Copy the full `SAVE` directory to a location outside the app if you
   already have a supported way to access it. Check the files on another
   device, a test profile or a compatible desktop Extended build before
   deleting anything. Include a mission or career save with a known state.
   The shipped Android build has no save export screen. Signing the APK
   with a debug key does not make the app debuggable, so `adb run-as` is
   unavailable on the shipped experimental APKs. Android's Auto Backup
   and device transfer rules include `SAVE` except `RESUME.SAV` and
   `LIFECYCLE.LOG`, but do not guarantee restore across certificates.
   If your only copy is in Android's private storage and you cannot verify
   a restore, keep the old app installed and use another device or profile for
   release testing.
3. If you have recovered manual save files, place a copy in the `SAVE`
   directory of a **separate copy** of your original game installation
   before importing that copy in Extended. The game reads the install's
   `SAVE` directory as a fallback and writes new saves to private storage.
   In the new installation, load the recovered mission or career and save it
   again. Reopen it and verify the mission or patrol state. Keep the backup
   until this test passes. This path does not restore an automatic resume
   snapshot or settings already overwritten by the app. It requires the
   save files themselves and has yet to be verified on a Galaxy S23 across
   signing certificates.

## Approval and release procedure

Use the [development and merge governance](#development-and-merge-governance)
for every PR included in a release. One release may collect several approved
PRs. The release has its own validation and authorization in addition to
those PRs. Experimental APKs come from development branches, use the
temporary version and debug signing described above, and support feature
validation. Official candidates use the persistent Android signing key.

1. **Authorize preparation.** Record the target version, exact approved
   `main` commit, included PRs, and the owner's explicit authorization to
   prepare the release candidate. An official tag or signed draft also
   requires authorization. Keep the signed package and its validation
   evidence linked to the tag and commit in GitHub.
2. **Plan device checks.** For the v0.9.0 baseline check the chart tools,
   waypoint placement, CLICK near the pinch area, clean exit, the telegraph
   in both lighting modes, and save/load and resume on the Galaxy S23. For
   the v1.0.0 candidates, also exercise Navigation Panel V1 and its
   interaction with those controls.
3. **Tag the baseline or a candidate.** Once authorized, the current touch
   baseline uses `v0.9.0` and the same signed draft workflow for internal
   validation. For an RC, create an annotated
   `vMAJOR.MINOR.PATCH-rc.N` tag on the current reviewed `main` commit and
   push it. Dispatch the workflow from `main` with that exact tag. The
   workflow checks that the tag resolves to the same commit as the run.

       git tag -a v1.0.0-rc.1 REVIEWED_MAIN_SHA -m "Silent Heritage Mobile v1.0.0-rc.1"
       git push origin refs/tags/v1.0.0-rc.1
       gh workflow run build-extended-apk.yml --ref main -f release_tag=v1.0.0-rc.1

4. **Validate the signed candidate.** Use the APK attached to the GitHub
   Release draft. Share it privately with approved testers as needed. Verify
   the APK version and code, certificate fingerprint, archive contents,
   checksums and commit. On the Galaxy S23, test clean installation and an
   update over the previous official APK when available, the included
   functionality, regressions, and save/load and save compatibility. Follow
   the [migration procedure](#preserve-saves-before-migrating-an-experimental-apk)
   when a signing certificate differs. Record the device, commit, test
   results, and known issues. The owner validates the candidate. Correct
   failures on a new branch through a new PR, then obtain authorization for
   a new RC after the fix is integrated.
5. **Prepare the stable draft.** After the owner authorizes preparation of
   the stable tag and draft, verify that the accepted RC commit is still the
   tip of `main`. Create and push the annotated stable tag on that commit and
   dispatch the workflow with the stable tag. If `main` has advanced, test a new RC before promoting it.
   Verify that the stable APK upgrades the signed RC on the S23 and opens its
   saves. The workflow creates a draft with the APK, notes, commit link,
   licenses and checksums. It leaves existing releases and drafts intact.
6. **Review distribution and publish by hand.** Confirm the APK uses
   `--edition=heritage --variant=extended --icon=sh-plate` and that the
   package checks passed. This packages the MIT-licensed engine, SDL
   (zlib license) and the project icon. It requires the user to supply
   Silent Hunter data. Review the licenses and contents of the APK, the
   source archives GitHub exposes with the tag, and any attachments for
   original game files, artwork, audio or other proprietary material.
   `.gitattributes` excludes the upstream screenshots showing original artwork
   from source archives. The workflow checks both GitHub formats.
   Verify applicable Google Play requirements before any Play distribution.
   Keep the engine distribution separate from the original resources and
   include only content with sufficient redistribution rights. Publish the
   draft only after the owner separately and explicitly authorizes public
   release of the specific version and artifacts. A public RC requires the
   same review and approval.

## Upstream release reference

The following procedure is retained for upstream. Its release and Homebrew
automation do not run in this Mobile fork.

### Upstream original procedure

How the packages of Silent Heritage are built, signed and published, the
one-time setup it relies on, and the steps of each release.

## How it works

Everything is done by the repository's workflows (`.github/workflows`):

- `ci.yml`, on the pushes to `main` and the pull requests: the tests (debug
  build with the sanitizers, both variants) and every package built as a
  check (`build.yml`). It has no secret.
- `release.yml`, on a pushed tag `vMAJOR.MINOR.PATCH[-suffix]`:
  1. checks the tag;
  2. builds every package, unsigned (`build.yml`, no secret);
  3. signs the Android packages in a job of the `release` environment,
     the only one with the release key, which runs no build
     (`android/sign_apk.sh`);
  4. creates a **draft** release: the packages, `SHA256SUMS`, GitHub's build
     provenance attestations of every file, the notes from the version's
     section of `CHANGELOG.md` (empty without one: write them in the draft)
     and the Android version code.
  Nothing is public until the draft is published by hand.
- `homebrew.yml`, on a published release (not a pre-release), or run by
  hand from `main` with a release's tag: sets the formula of
  [conning-tower/homebrew-tap](https://github.com/conning-tower/homebrew-tap)
  to the release's tag and commit (and its SDL to the commit
  `CMakeLists.txt` pins) and pushes it to the tap's `main`, whose workflow
  builds it on a Mac. Its job, in the `homebrew` environment, holds the
  tap's deploy key.

The packages, for the classic (`SilentHeritage-…`) and the extended
(`SilentHeritageExtended-…`) variants:

| Platform | File | Built by |
|---|---|---|
| Android 7.0+ (arm64-v8a, x86_64) | `…-<version>-android.apk` | `android/build_apk.sh --unsigned`, then `android/sign_apk.sh` |
| Linux x86_64, aarch64 (glibc 2.35+) | `…-<version>-linux-<arch>.tar.gz`, `…-<version>-linux-<arch>.AppImage` | `packaging/build_desktop.sh linux`, in Ubuntu 22.04 |
| Windows x64 | `…-<version>-windows-x64.zip` | `packaging/build_desktop.sh windows` (mingw-w64 cross build) |
| macOS 13.3+ (Apple Silicon, Intel) | `…-<version>-macos.dmg` | `packaging/build_desktop.sh macos`, on macOS 15 (the icons made on Linux) |

Versions: the version name is the tag without its `v`; the Android version
code is `release.yml`'s run number, so that it grows with every release,
pre-releases included. Keep the workflow's file name: a renamed workflow
counts from 1 again. Re-running a failed release keeps its run number.

The Silent Hunter edition (`SH_EDITION=hunter`, the original game files
embedded) is never built by a workflow: CMake and `android/build_apk.sh`
refuse it when the `CI` environment variable is set.

## One-time setup

### 1. The Android release key

Every update of an Android app must be signed with the same key as the
installed one: losing the key means no more updates (only a new app), and
anyone holding it can sign an "update" users will accept. Make it on your
own computer:

    keytool -genkeypair -keystore silentheritage-release.p12 -storetype PKCS12 \
      -alias silentheritage -keyalg RSA -keysize 4096 -validity 18250 \
      -dname "CN=<your name>, O=Conning Tower"

with a long random password (e.g. `openssl rand -base64 24`); a PKCS12
keystore has one password for the store and the key. 50 years of validity:
Google Play wants a key valid past 2033. Note its fingerprint, which users
and stores check:

    keytool -list -v -keystore silentheritage-release.p12

(it asks for the password; the fingerprint is the `SHA256:` line of
"Certificate fingerprints").

Keep two offline copies of the keystore (e.g. an encrypted USB key and a
password manager's file attachment) and the password in your password
manager. The keystore never goes into the repository (`.gitignore` excludes
`*.p12`, `*.keystore`, `*.jks`).

### 2. The `release` environment

Settings → Environments → New environment, named `release`:

- Deployment branches and tags → Selected branches and tags → Add
  deployment branch or tag rule: type **Tag**, pattern `v*`. Only the
  release workflow of a `v*` tag can use its secrets.
- No required reviewers: a release stops as a draft anyway.
- Environment secrets:
  - `ANDROID_KEYSTORE_BASE64`: the keystore in base64,
    `base64 -w0 silentheritage-release.p12` (on macOS `base64 -i …`);
  - `ANDROID_KEY_ALIAS`: `silentheritage`;
  - `ANDROID_KEYSTORE_PASSWORD`: its password;
  - `ANDROID_KEY_PASSWORD`: only for a key whose password differs (not
    with PKCS12).

Do not add the key as a repository secret: those reach every workflow.

### 3. The repository's settings

- Settings → Rules → Rulesets → New ruleset → New tag ruleset: name
  `release tags`, enforcement Active, target tags matching `v*`, rules
  "Restrict creations", "Restrict updates" and "Restrict deletions", bypass
  list "Repository admin". Only you can create, move or delete a release
  tag. (Rulesets on a private repository need a paid plan; they are free
  on a public one.)
- Settings → Actions → General:
  - Actions permissions: "Allow conning-tower, and select non-conning-tower,
    actions and reusable workflows" with "Allow actions created by GitHub"
    (the workflows use only `actions/*`, pinned to a commit);
  - Fork pull request workflows: "Require approval for all external
    contributors";
  - Workflow permissions: "Read repository contents and packages
    permissions" (the workflows ask for more where they need it), "Allow
    GitHub Actions to create and approve pull requests" unchecked.
- Settings → Advanced Security (Code security): Dependabot alerts and
  security updates, secret scanning and push protection on. Dependabot
  proposes the actions' new versions monthly (`.github/dependabot.yml`).
- The Linux aarch64 packages build on GitHub's `ubuntu-24.04-arm` runners,
  free for public repositories. While the repository is private, that job
  may wait for a runner that never comes: make the repository public
  before the first release.
- Your account: two-factor authentication (a release only needs a push of a
  tag: whoever holds your account can release).

### 4. Android developer verification

Google requires apps installed outside Google Play on certified devices to
come from a verified developer (from September 2026 in Brazil, Indonesia,
Singapore and Thailand, then elsewhere). Your verified Google Play Console
account covers the identity. Register the packages
`com.conningtower.silentheritage` and
`com.conningtower.silentheritage.extended` with the release key's SHA-256
fingerprint, from the Play Console (Android developer verification). Proving
that you hold the key means signing what the console asks for with it, on
your computer. Google's steps change; follow the console.

### 5. The Homebrew tap's deploy key

`homebrew.yml` pushes to the tap with a key that can write to it only:

    ssh-keygen -t ed25519 -N "" -C "SilentHeritage homebrew.yml" -f homebrew-tap-key

- In conning-tower/homebrew-tap: Settings → Deploy keys → Add deploy key,
  title `SilentHeritage releases`, the content of `homebrew-tap-key.pub`,
  "Allow write access" checked.
- In SilentHeritage: Settings → Environments → New environment, named
  `homebrew`, with the deployment rules of `release` (type **Tag**,
  pattern `v*`) and of the runs by hand (type **Branch**, pattern
  `main`), and the environment secret `HOMEBREW_TAP_DEPLOY_KEY`: the
  content of `homebrew-tap-key` (the private key).
- Delete both files: a lost key is replaced by a new one made the same way.

If a ruleset protects the tap's `main`, add the deploy key to its bypass
list.

## A release

1. In `CHANGELOG.md`, add the version's section at the top, e.g.
   `## [1.0.0] - 2026-11-02`, with its changes: the release's notes. Without
   one, the draft's notes are empty.
2. Commit and push to `main`; wait for `ci` to pass.
3. Tag and push the tag:

       git tag -a v1.0.0 -m "Silent Heritage 1.0.0"
       git push origin v1.0.0

4. Follow the `release` run in the Actions tab (about 20 minutes).
5. On the Releases page, open the draft and check it: the files (2 APKs, 4
   tarballs, 4 AppImages, 2 zips, 2 disk images, `SHA256SUMS`), the notes, the
   pre-release mark for a suffixed version. To check an APK's signature:
   `apksigner verify --print-certs <apk>` shows the release key's SHA-256.
6. Publish.
7. Homebrew: publishing starts the `homebrew` run, which pushes the
   formula's update to the tap; check that the tap's `tests` run then
   passes.

A failed run: fix the cause, then either re-run the failed jobs (same
version code), or delete the tag (`git push origin :v1.0.0`, `git tag -d
v1.0.0`) and the draft if one was made, and tag again (new version code). A
re-run of a release whose draft exists replaces its files.

## Code signing policy

The policy that a code signing service (SignPath Foundation for the Windows
executables, once accepted) asks for.

- The signed files are built by the release workflow from the repository's
  sources at the release's tag, on GitHub's runners; their build provenance
  is attested by GitHub.
- Authors, reviewers and approvers: Mathias Kende, the only committer and
  the only one who can push release tags. Contributions from others come
  as pull requests, reviewed before they are merged.
- The release key is held by the maintainer and the repository's
  `release` environment only; it signs only the release workflow's
  packages.
- Privacy: the programs collect nothing and connect to nothing.

## Later

- Windows code signing: apply to the SignPath Foundation's free programme
  for open-source projects (https://signpath.org) once the repository is
  public and has a release. When accepted, a signing job submitting the
  `.exe` files to SignPath, with its API token in the `release`
  environment, goes before the zips are made.
- F-Droid: the Android packages are reproducible (the same sources, SDK,
  NDK and JDK give the same unsigned package, from a clean checkout:
  `build_apk.sh` reuses the SDL sources of a `build/linux` directory, whose
  path then differs in the native library's build ID), so that F-Droid can
  publish them with this signature. Its recipe (in the fdroiddata repository) runs
  `android/build_apk.sh --unsigned` with the release's `SH_VERSION_NAME`
  and `SH_VERSION_CODE` (in the release's notes) and `SOURCE_DATE_EPOCH` of
  the tag's commit.
- Google Play: an Android App Bundle (`aapt2 link --proto-format` and
  bundletool), uploaded with Play App Signing set to the release key
  (exported with Google's PEPK tool) so that Play's packages and these
  update each other.
