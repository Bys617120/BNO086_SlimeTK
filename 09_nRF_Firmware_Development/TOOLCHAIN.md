# nRF52840 Toolchain Record

Initial setup date: 2026-07-27
Host: Apple Silicon (`arm64`), macOS 27.0

## Installed host tools

- nRF Connect for Desktop: 5.3.2
- Visual Studio Code: 1.114.0 arm64
- Nordic nRF Connect VS Code extension: 2026.7.2128
- Nordic extension pack: 2025.4.4
- nrfutil core: 8.2.0
- nrfutil toolchain-manager command: 0.15.0
- nrfutil device command: 2.19.4
- Homebrew CMake: 4.4.0
- Homebrew Ninja: 1.13.2
- Homebrew ccache: 4.13.6_1
- Homebrew gperf: 3.3
- Homebrew device-tree compiler: 1.8.1

## Nordic v3.1.1 toolchain bundle

- Installed by: `nrfutil toolchain-manager install --ncs-version v3.1.1`
- Bundle path: `/opt/nordic/ncs/toolchains/561dce9adf`
- Bundle ID: `561dce9adf`
- west: 1.4.0
- bundled CMake: 3.21.0
- bundled Ninja: 1.10.2
- ARM compiler: `arm-zephyr-eabi-gcc 12.2.0`
- Zephyr SDK: 0.17.0

Invoke tools without changing the global shell configuration:

```bash
nrfutil toolchain-manager launch --ncs-version v3.1.1 -- west --version
```

## Nordic v3.3.0 toolchain bundle

- Installed by: `nrfutil toolchain-manager install --ncs-version v3.3.0`
- Bundle path: `/opt/nordic/ncs/toolchains/0c0f19d91c`
- Bundle ID: `0c0f19d91c`
- west: 1.5.0
- bundled CMake: 4.2.1
- ARM compiler: `arm-zephyr-eabi-gcc 12.2.0`
- Zephyr SDK: 0.17.0

Invoke it explicitly:

```bash
nrfutil toolchain-manager launch --ncs-version v3.3.0 -- west --version
```

## Environment policy

- Do not add Nordic toolchain directories to the user's global shell profile.
- Launch every build through `nrfutil toolchain-manager launch` so the selected
  bundle is explicit.
- Keep Tracker and Receiver SDK workspaces separate because their official
  manifests currently target different NCS branches.
- Record the exact NCS and transitive `west` revisions used for each baseline.

## Known host warning

Homebrew reports macOS 27 as a pre-release/Tier-2 host. The Homebrew nrfutil
cask also carries a future deprecation warning related to Gatekeeper assessment,
although the installed binary has a valid Nordic Developer ID signature and ran
successfully. Baseline builds must be used as the functional acceptance test.
