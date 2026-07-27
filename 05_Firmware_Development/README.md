# Firmware Development Workspace

> Historical comparison baseline: the final product MCU changed to nRF52840 on
> 2026-07-27. Do not add final-product implementation here; use
> `07_nRF52840_Migration/` and the pinned SlimeNRF sources instead.

Purpose: maintain an editable BNO086 firmware checkout without modifying the locked upstream baseline in `01_Firmware_Source/SlimeVR-Tracker-ESP-Upstream/`.

## Local layout

- `SlimeVR-Tracker-ESP-BNO086/`: editable local Git checkout, ignored by the parent repository.
- `Artifacts/`: generated firmware binaries and build logs, ignored by the parent repository.
- `TOOLCHAIN.md`: installed IDE/tool versions and reproducibility notes.
- `BUILD_BASELINE.md`: baseline build command, result, output sizes, and hashes.

## Source baseline

- Upstream: https://github.com/SlimeVR/SlimeVR-Tracker-ESP
- Commit: `5e680f7cb0912a2de28574fba3530c4bcd99a959`
- Local development branch: `bno086-development`
- Initial target: PlatformIO environment `BOARD_WROOM32` (`esp32dev`)

The first build must remain source-identical to the locked upstream commit. BNO086-specific naming or driver changes begin only after the reproducible baseline succeeds.

## Recreate the editable checkout

```bash
git clone https://github.com/SlimeVR/SlimeVR-Tracker-ESP.git SlimeVR-Tracker-ESP-BNO086
cd SlimeVR-Tracker-ESP-BNO086
git checkout -b bno086-development 5e680f7cb0912a2de28574fba3530c4bcd99a959
```

## Baseline build

```bash
./05_Firmware_Development/scripts/build_wroom32.sh
```

Do not place Wi-Fi credentials, tokens, serial numbers, or private network settings in tracked files.
