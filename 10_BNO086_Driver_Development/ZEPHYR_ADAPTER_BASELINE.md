# BNO086 Zephyr Adapter Compile Baseline

Build date: 2026-07-27
Result: PASS

## Scope

This milestone proves that the portable BNO086 protocol/transport sources and
the Zephyr I2C/GPIO adapter compile with the locked SlimeNRF Tracker and Nordic
NCS v3.1.1 environment for `promicro_uf2/nrf52840/i2c`.

It is a compile baseline, not a claim that a physical BNO086 has communicated
successfully.

## Inputs

- Tracker application commit: `aa93e5c815b0c236121edc39946bd43afb35bbe7`
- Nordic NCS: v3.1.1 bundle `561dce9adf`
- Board: `promicro_uf2/nrf52840/i2c`
- BNO086 I2C address in compile overlay: `0x4A`
- HINT compile pin: ProMicro `P0.17`, active low with pull-up
- Reset and BOOT pins: intentionally unassigned

## Build integration

The local editable Tracker workspace applies
the block in `integration/SlimeNRF_BNO086_sources.cmake` after its existing
source/include configuration. Both the upstream SoC overlay and the BNO086
overlay must be passed because an explicit `DTC_OVERLAY_FILE` replaces the
application's automatic overlay discovery.

```bash
nrfutil toolchain-manager launch --ncs-version v3.1.1 \
  --chdir 09_nRF_Firmware_Development/SDK_Workspaces/tracker-ncs -- \
  west build \
  --board promicro_uf2/nrf52840/i2c \
  --pristine=always \
  09_nRF_Firmware_Development/Tracker_Workspace \
  --build-dir 09_nRF_Firmware_Development/Tracker_Workspace/build-bno086-adapter \
  -- \
  -DNCS_TOOLCHAIN_VERSION=NONE \
  -DBOARD_ROOT=09_nRF_Firmware_Development/Tracker_Workspace \
  '-DDTC_OVERLAY_FILE=09_nRF_Firmware_Development/Tracker_Workspace/socs/nrf52840_i2c.overlay;10_BNO086_Driver_Development/zephyr/overlays/promicro_uf2_nrf52840_bno086.overlay'
```

Absolute paths may be required by `west` when invoking the command from a
different directory.

## Compile evidence

All three driver objects compiled for Cortex-M4F:

| Object | Text | Data | BSS |
| --- | ---: | ---: | ---: |
| `bno086_protocol.c.obj` | 1,098 B | 0 B | 0 B |
| `bno086_transport.c.obj` | 312 B | 0 B | 0 B |
| `bno086_zephyr_i2c.c.obj` | 1,025 B | 0 B | 0 B |

The linked firmware still reports the upstream baseline totals because no
runtime Tracker code references the new adapter yet and linker garbage
collection removes the unused sections:

- Flash: 228,412 B / 948 KiB, 23.53%
- RAM: 42,112 B / 252 KiB, 16.32%

Generated compile-baseline hashes:

- `zephyr.elf`: `10cf516117092f73faf1c064e923be2416b6fedd2795d957ca6c5d2fede92733`
- `zephyr.uf2`: `e096e0b4da9a3b818956f0aa6a9087bf72ed87a4e618feffb67a56131832f76c`

Build outputs remain in ignored local directories and are not redistributed.

## Verified devicetree result

- I2C node resolves as `/soc/i2c@40003000/imu@4a` with `reg = <0x4a>`.
- `bno086-hint-gpios` resolves to `P0.17`, active low, pull-up enabled.
- The original `imu@0` scan placeholder is deleted to avoid an invalid unit
  address and duplicate node.

## Next gate

Add the BNO086 device state machine that initializes the adapter, receives the
startup advertisement/reset response, requests Product ID, enables report
`0x29` at 100 Hz, and exposes direct quaternion output to the Tracker loop.
