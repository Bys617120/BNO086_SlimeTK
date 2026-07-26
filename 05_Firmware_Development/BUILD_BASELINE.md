# ESP32-WROOM-32 Baseline Build

Build completed: 2026-07-27 07:09:16 CST (UTC+08:00)

## Result

- Status: **SUCCESS**
- Source commit: `5e680f7cb0912a2de28574fba3530c4bcd99a959`
- Local branch: `bno086-development`
- Source modifications at build time: none
- PlatformIO environment: `BOARD_WROOM32`
- Board: `esp32dev`
- Build mode: release
- Build duration after dependencies were installed: 43.36 seconds
- RAM: 49,292 / 327,680 bytes, 15.0%
- Flash: 1,193,825 / 1,310,720 bytes, 91.1%

## Effective BNO08x configuration

The upstream board defaults generated these relevant flags:

```text
-DBOARD=BOARD_WROOM32
-DPIN_IMU_SDA=21
-DPIN_IMU_SCL=22
-DPIN_IMU_INT=23
-DPIN_IMU_INT_2=25
-DSENSOR_DESC_LIST='SENSOR_DESC_ENTRY(IMU_BNO085,... ) ...'
```

`IMU_BNO085` is the upstream historical configuration name used for both BNO085 and BNO086. This successful compile proves only that the current BNO08x path builds for ESP32; it does not prove physical BNO086 compatibility.

## Reproducible command

From the editable firmware checkout:

```bash
PATH="/usr/local/opt/python@3.14/libexec/bin:$PATH" pio run -e BOARD_WROOM32
```

Or from the parent project:

```bash
./05_Firmware_Development/scripts/build_wroom32.sh
```

The PATH prefix is required because the upstream `platformio.ini` invokes `python`, while the default Homebrew PATH exposes `python3` only.

## Host dependency workaround

The upstream preprocessor requires `jsonschema==4.22.0`. The Homebrew PlatformIO 6.1.19 private Python environment did not have working pip module entry points, so the exact package and its dependencies were installed into the PlatformIO private site-packages using the Homebrew Python pip module with `-S`.

This is a host-tool workaround only; no firmware source file was changed. If PlatformIO is reinstalled or upgraded, verify `jsonschema` again before building.

## Tool and package versions

- PlatformIO Core: 6.1.19
- Python shim: 3.14.6
- Platform: `espressif32 6.7.0`
- Arduino ESP32 framework: `3.0.1+sha.cc50d90`
- Arduino ESP32 libraries: `5.1.0+sha.442a798083`, sourced from the upstream 3.0.1 release archive
- Xtensa ESP32 toolchain: `12.2.0+20230208`
- esptool.py: 4.5.1
- CmdParser: `sha.dcaa7ea`
- base64: `1.4.0+sha.ac168f5`
- Adafruit MCP23017: `2.3.2+sha.9e67e37`
- Adafruit BusIO: 1.17.4
- PCA9547: `0.1.1+sha.1286452`

## Build artifact hashes

The generated files remain in the ignored local `.pio` directory.

| File | Size | SHA-256 |
|---|---:|---|
| `firmware.bin` | 1,200,416 bytes | `172e6bc7a2c6f4eb7e91742de036a8774e824f0aed3e8ae1dd8c56a0090e5d07` |
| `firmware.elf` | 19,409,908 bytes | `c75b5f959d65823f3c45d95c7f8b4d775a9f828915013f19a5f9a4c4c50db082` |
| `bootloader.bin` | 18,288 bytes | `eb71268df5068bb67fb9e5774887a2a08a3384bf728554359e2c9399b594346a` |
| `partitions.bin` | 3,072 bytes | `148b959cbff1c38aa8e1d5c0ba9d612c54997b945e56a63f41223eef650653a1` |

## Next firmware task

Create host-side tests for SHTP framing, SH-2 Product ID responses, Set Feature commands, fixed-point quaternion conversion, malformed packets, timeouts, and recovery. BNO086-specific production claims remain blocked until physical hardware arrives.
