# Code signing policy

Free code signing provided by SignPath.io, certificate by SignPath Foundation.

This policy covers the Windows client binaries published at
https://github.com/muyan410/-ww2warbirds1943-/releases .

Until the project is approved and a signed release is published, all releases
are unsigned and Windows SmartScreen may warn about them. The publisher name
shown on signed files will be **SignPath Foundation**, not the individual
maintainer.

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
| `glew32.dll`, `glfw3.dll` | ❌ | upstream OSS binaries, unmodified and unsigned |
| `fallback/opengl32.dll` (Mesa) | ❌ | upstream OSS compatibility fallback, unsigned |
| `*.ini`, `*.h`, `LICENSE`, notices | ❌ | non-executable files |
| `ww2_hub.exe` (server relay) | ❌ | not part of the client package, not distributed via Releases |

See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for origins and licenses.

## How a release is built and signed

- Windows binaries are built **only** by this repository's GitHub Actions
  workflow, from tagged source, on **GitHub-hosted Windows runners**
  (`windows-latest`). No self-hosted runner is used.
- Binaries built on a personal computer are **never** submitted for signing.
- The unsigned package is uploaded as a GitHub Actions workflow artifact
  **before** the signing request is sent.
- Build scripts and CI configuration are reviewed with particular care;
  changes to them require the same review as source changes.
- Every release signing request requires **manual approval** in SignPath
  before a signature is applied.
- `ProductName` is fixed to `WW2Warbirds1943` and `ProductVersion` to
  `0.1.0.0` via `app.rc`, so artifact configuration stays stable across
  releases.
- The server-side relay component is a separate deployment, is not built by
  this CI, and is not shipped to players.

## Networking and privacy

The game is fully playable offline. Multiplayer starts **only** after a player
actively selects a server node and clicks connect; either player may disconnect
at any time. The client does not scan ports, does not modify firewall or router
settings, does not bypass any operating-system security control, and does not
run in the background without the user starting it.

Because connecting uses preset public relay endpoints, the full disclosure,
the "show at install / first use" notice and the option to disable networking
are documented in [PRIVACY.md](PRIVACY.md). That policy is linked from the
README and from every Release page.

## Reporting a problem with a signed file

Please report privately via GitHub Security Advisories on this repository.
