# Code signing policy

Free code signing provided by SignPath.io, certificate by SignPath Foundation.

This policy covers the Windows client binaries published at
https://github.com/muyan410/-ww2warbirds1943-/releases and distributed from
the project download page at https://ww2warbirds1943.com/ .

Both locations provide the same client package. The phrase
**"Code signing policy"** and a link to this file appear on the project home
page (README.md) and on the download page. The current **Privacy Policy** is
published at https://ww2warbirds1943.com/privacy.html and mirrored in this
repository as [PRIVACY.md](PRIVACY.md). The site's `changelog.html` is a
version-history page recording features and fixes, not a privacy policy; an
earlier `game-info.html` page has been removed from the site. Those pages are
not sources of the current disclosure.

## Project status and release history

The project has been publicly released in the form that is to be signed:
Windows x64 client packages (v1.0.0 and v1.0.1) are available from the
download page, which describes the software, its controls and system
requirements. The site is indexed by search engines and receives organic
visits. These are provided as evidence of an established, publicly available
project; they are not a substitute for the build-verification requirements
below.

Unsigned packages remain available until the application is approved. After
approval, signed packages built by this repository's CI replace them. Browsers
and Windows SmartScreen may warn about unsigned downloads in the meantime.

The publisher name shown on signed files will be **SignPath Foundation**, not
the individual maintainer.

## Team roles

| Role | Member |
|---|---|
| Authors / committers | muyan410 |
| Reviewers | muyan410 |
| Signing approvers | muyan410 |

The project has a single maintainer holding all roles. Pull requests from
contributors without direct commit access are reviewed before merge.
Multi-factor authentication is enabled for all GitHub and SignPath accounts
used for release signing.

## What is signed

| File | Signed? | Reason |
|---|---|---|
| `ww2.exe` | ✅ | built from `ww2.c` in this repository |
| `ww2net.dll` | ✅ | built from `ww2net.c` in this repository |
| `ww2gfx.dll` | ✅ | built from `ww2gfx.c` in this repository |
| `WW2Warbirds_1943.exe` (Inno Setup installer) | ⏳ planned | built from `setup.iss`; the ISCC step is not yet in `build.yml` and will be added before the first signing request |
| `glew32.dll`, `glfw3.dll` | ❌ | upstream OSS binaries, unmodified and unsigned |
| `fallback/opengl32.dll` (Mesa) | ❌ | upstream OSS compatibility fallback, unsigned |
| `*.ini`, `*.h`, `LICENSE`, notices | ❌ | non-executable files |
| `ww2_hub.exe` (server relay) | ❌ | separate server deployment, not distributed to players |

Any additional installer executable shipped in the download package must also
be built from this repository's source by the same GitHub Actions workflow
before it can be added to the signing configuration. Binaries built on a
personal computer are never submitted for signing.

See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for origins and licenses.

## How a release is built and signed

- Windows binaries are built **only** by this repository's GitHub Actions
  workflow, from tagged source, on **GitHub-hosted Windows runners**
  (`windows-latest`). No self-hosted runner is used.
- The unsigned package is uploaded as a GitHub Actions workflow artifact
  **before** the signing request is sent.
- Build scripts and CI configuration are reviewed with particular care;
  changes to them require the same review as source changes.
- Every release signing request requires **manual approval** in SignPath
  before a signature is applied.
- `ProductName` is fixed to `WW2Warbirds1943` and `ProductVersion` to
  `1.0.1.0` via `app.rc`, matching the version shown on the download page.
- The server-side relay component is a separate deployment, is not built by
  this CI, and is not shipped to players.

## Networking and privacy

This is an online-capable game. In multiplayer mode the client connects to
official servers for account matchmaking, multiplayer state synchronisation
(position, actions, match statistics) and anti-cheat verification. It collects
only the minimum data required to operate and does not collect real names,
phone numbers or postal addresses. The single-player portion runs without any
network access.

The client does not scan ports, does not modify firewall or router settings,
does not bypass any operating-system security control, does not upload user
files and does not run in the background without the user starting it.
Save data, settings and crash logs stay on the user's machine; the crash log is
never sent automatically. No advertising, analytics, social-sharing or payment
SDKs are integrated.

The full disclosure, including the currently deployed server endpoints, is
published at https://ww2warbirds1943.com/privacy.html and mirrored in
[PRIVACY.md](PRIVACY.md), and is linked from the download page.

The installer displays the same policy text on its information page
(`InfoBeforeFile=install_notes.txt`) **before any file is written** and requires
explicit acceptance; declining terminates the setup without writing anything to
the game directory. The installer also offers an optional "offline only" choice
that writes `network.offline=1` to `config.ini`, which the client reads before
attempting any connection. No age-specific wording is used.

## Reporting a problem with a signed file

Please report privately via GitHub Security Advisories on this repository.
