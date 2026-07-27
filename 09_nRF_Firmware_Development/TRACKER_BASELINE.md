# Tracker Baseline Build

Build date: 2026-07-27
Result: PASS

## Reproducible inputs

- Application: SlimeVR/SlimeVR-Tracker-nRF
- Application commit: `aa93e5c815b0c236121edc39946bd43afb35bbe7`
- Local development branch: `bno086-nrf-development`
- Nordic toolchain: NCS v3.1.1 bundle `561dce9adf`
- NCS manifest commit: `0ffb46b8b9ae31bfd313a49789844406f4fb1fdb`
- Frozen active manifest: `Manifests/TRACKER_NCS_V3.1.1_ACTIVE.yml`
- Board target: `promicro_uf2/nrf52840/i2c`
- BNO086 changes: none; this is the unmodified upstream baseline

## Build command

Run from the repository root. Local SDK and application workspaces are ignored
by Git.

```bash
nrfutil toolchain-manager launch --ncs-version v3.1.1 \
  --chdir 09_nRF_Firmware_Development/SDK_Workspaces/tracker-ncs -- \
  west build \
  --board promicro_uf2/nrf52840/i2c \
  --pristine=always \
  /absolute/path/to/09_nRF_Firmware_Development/Tracker_Workspace \
  --build-dir /absolute/path/to/09_nRF_Firmware_Development/Tracker_Workspace/build \
  -- \
  -DNCS_TOOLCHAIN_VERSION=NONE \
  -DBOARD_ROOT=/absolute/path/to/09_nRF_Firmware_Development/Tracker_Workspace
```

## Memory use

| Region | Used | Available | Use |
| --- | ---: | ---: | ---: |
| Flash | 228,412 B | 948 KiB | 23.53% |
| RAM | 42,112 B | 252 KiB | 16.32% |

This leaves substantial headroom for a native BNO086 SHTP/SH-2 driver and its
buffers.

## Generated artifacts

Generated binaries are kept locally under `Artifacts/Tracker_Baseline/` and
are intentionally ignored by Git.

| Artifact | Size | SHA-256 |
| --- | ---: | --- |
| `SlimeNRF_ProMicro_I2C_Tracker.uf2` | 457,216 B | `3dbf8de288aa8123a5797dfb455d0a9005dcf1aa3beb9b3caa36c6d39e9e4385` |
| `SlimeNRF_ProMicro_I2C_Tracker.hex` | 642,415 B | `ec70bcf057c9b710a9bfdf0d5e500c3b3708a66fb87f19c945cafc711a19660b` |
| `SlimeNRF_ProMicro_I2C_Tracker.elf` | 6,985,880 B | `61e9d9fcf6170dd686156195012a22d314645ea43f724e00cd33e68bef78c50e` |
| `SlimeNRF_ProMicro_I2C_Tracker_merged.hex` | 628,016 B | `eea01134b10b90eea0ba44d82fbb22c904985fa016f600d049f155253d08ccfb` |

## Baseline warnings

- The local clone has no release tag, so upstream CMake reports an unknown
  tag/version. This does not prevent a successful build.
- Upstream `config.c` calls `printk` without a visible prototype and produces
  an implicit-declaration warning.
- The generic Pro Micro configuration reports absent optional button, dock,
  charge, standby, DCDC, and LDO GPIOs.
- Devicetree reports duplicate unit-address warnings for disabled or scan
  placeholder nodes. These are inherited from upstream and did not stop the
  baseline build.

These warnings are recorded rather than silently changed so the BNO086 work
starts from a verifiable upstream baseline.
