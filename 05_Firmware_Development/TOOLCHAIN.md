# Development Toolchain

Recorded: 2026-07-27

## Installed tools

- macOS: 27 pre-release environment reported by Homebrew; Homebrew classifies it as Tier 2.
- Visual Studio Code: 1.114.0, arm64.
- PlatformIO IDE extension: `platformio.platformio-ide` 3.3.4.
- PlatformIO Core: 6.1.19.
- Python shim used by the build: 3.14.6; PlatformIO manages its own compiler packages and embedded toolchains.

## Firmware-pinned build dependencies

The upstream `platformio.ini` fixes the ESP32 baseline to:

- Environment: `BOARD_WROOM32`
- Board: `esp32dev`
- Platform: `espressif32 @ 6.7.0`
- Framework: Arduino
- Arduino ESP32 framework: upstream tag/commit `3.0.1`
- Arduino ESP32 libraries: release `3.0.1`

PlatformIO downloads these dependencies into the user's PlatformIO package cache. Their installed versions and the complete build output are recorded after the first successful build.

The upstream preprocessor also requires `jsonschema==4.22.0`. See `BUILD_BASELINE.md` for the Homebrew PlatformIO workaround used on this machine.

## IDE command

The VS Code application is installed at `/Applications/Visual Studio Code.app`. Its command-line launcher is available inside the application bundle even if `code` is not globally configured:

```bash
/Applications/Visual\ Studio\ Code.app/Contents/Resources/app/bin/code
```
