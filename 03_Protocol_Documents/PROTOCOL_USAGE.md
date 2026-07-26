# BNO086 Protocol Usage in SlimeVR

Firmware baseline: SlimeVR Tracker ESP commit `5e680f7cb0912a2de28574fba3530c4bcd99a959`

This document maps the frozen CEVA/Hillcrest specifications to the existing BNO08x driver. It is a development checklist, not a claim that the current driver is fully compliant.

## 1. SHTP framing and transport

Primary reference: Sensor Hub Transport Protocol 1000-3535 v1.10, sections 2 and 3.

- Every transfer starts with a 4-byte header: length LSB, length MSB, channel, sequence number.
- Length includes the header. Bit 15 indicates continuation; bits 14:0 carry the remaining cargo-plus-header length.
- `0xFFFF` is invalid. The theoretical cargo limit is 32766 minus the four header bytes.
- Sequence numbers increment for every cargo or continuation. Each channel and direction has an independent sequence.
- Startup advertisement must complete before the hub sends other application data.
- Reads should begin only after HINT is asserted.
- I2C repeated-start transfers are not supported; each SHTP I2C transfer must end with STOP.
- The host must obey advertised maximum cargo and transfer lengths and reassemble fragmented cargoes.

### Current driver mapping

- `lib/bno080/BNO080.cpp` reads the four header bytes and maintains per-channel transmit sequence counters.
- The receive path clears bit 15 and explicitly ignores continuation state.
- `lib/bno080/BNO080.h` sets `MAX_PACKET_SIZE` to 128 bytes; excess data is discarded.

### Required tests or fixes

1. Parse and preserve the continuation flag before masking the length.
2. Track receive sequence numbers independently by channel and direction.
3. Reassemble multi-transfer cargoes and reject channel/sequence discontinuities.
4. Bound total cargo length and detect `0`, `0xFFFF`, short headers, overflow, and truncation.
5. Verify ESP I2C transactions end with STOP and do not depend on a repeated-start read pattern.
6. Capture the real BNO086 startup advertisement to learn its advertised maximum sizes.

## 2. SH-2 channel usage

Primary reference: SH-2 SHTP Reference Manual 1000-3600 v1.6, section 2.

Relative to base channel `N`:

| Channel | Direction | Use |
|---|---|---|
| `N` | host write / hub read | Device command and response; command `1` resets the device and response `1` means reset complete. |
| `N+1` | both | SH-2 control reports, including Set Feature, Get Feature, Product ID, command responses, and non-sensor reports. |
| `N+2` | hub read | Normal input reports. |
| `N+3` | hub read | Wake input reports. |
| `N+4` | hub read | Compact Gyro-Integrated Rotation Vector reports. |

The startup advertisement also provides channel names and report-length pairs. The future robust implementation should use or validate these values instead of depending only on fixed channel assumptions.

## 3. Product identity and reset cause

Primary reference: SH-2 Reference Manual v1.9, sections 6.3.1 and 6.3.2.

- Product ID Request is `0xF9` on the SH-2 control channel.
- Product ID Response is `0xF8` and contains reset cause, software version, part number, build number, and patch version.
- Reset causes include power-on, internal system reset, watchdog, and external reset values.

The current library requests and parses this response but does not map the returned identity to BNO080/BNO085/BNO086. Hardware validation must store the complete raw response from at least two verified BNO086 samples before an identification table is implemented.

## 4. Enabling the SlimeVR orientation report

Primary reference: SH-2 Reference Manual v1.9, sections 6.5.4 and 6.5.43.

- Set Feature Command prefix: `0xFD`.
- Target feature for the initial tracker: ARVR-Stabilized Game Rotation Vector, report ID `0x29`.
- Initial interval: `10,000 us`, equivalent to `100 Hz`.
- The current SlimeVR wrapper calls `enableARVRStabilizedGameRotationVector(10)`, and the low-level library converts the 10 ms request into the microsecond interval field.

The exact 17-byte Set Feature payload must be covered by a golden-vector unit test, including little-endian report interval, batch interval, feature flags, and sensor-specific configuration.

## 5. Quaternion decoding

Primary reference: SH-2 Reference Manual v1.9, section 6.5.43.

ARVR-Stabilized Game Rotation Vector input report `0x29` contains:

- report ID, sequence, status, and delay;
- signed 16-bit quaternion components in the order `i, j, k, real`;
- Q point 14, so each raw component converts as `raw / 16384.0`.

Tests must verify sign extension, little-endian decoding, component order, normalization tolerance, invalid all-zero data, and the later SlimeVR coordinate/installation transform. The protocol format alone does not define the final body-coordinate mapping.

## 6. Calibration

Primary reference: SH-2 Reference Manual v1.9, sections 5.6, 6.4.6, 6.4.10, and 6.4.12.

- ME Calibration command ID is `0x07`.
- Simple Calibration command ID is `0x0C`.
- Interactive Calibration command ID is `0x0E`.
- The BNO08X data sheet states that BNO086 adds Interactive Calibration.

The existing SlimeVR BNO086 branch still contains `TODO: Find default flags for BNO086`. Therefore the project must not invent calibration defaults from the BNO085 path. First capture the startup state and command responses from real BNO086 hardware, then document any override.

## 7. Error and recovery behavior

Relevant references: SHTP sections 5.1.2 and SH-2 command/reset sections.

The test harness should cover:

- invalid `0xFFFF` length and null header;
- short or oversized transfer;
- duplicate, missing, or discontinuous sequence numbers;
- fragmented cargo with channel change;
- SHTP Error List response;
- unsolicited reset response and reset cause;
- timeout waiting for Product ID or feature data;
- recovery without locking the sensor task or Wi-Fi task.

## Implementation decision

The documents support the current staged approach:

1. Use explicit `IMU_BNO086` over I2C.
2. Validate the existing common SH-2 report path at 100 Hz.
3. Add protocol tests before changing transport code.
4. Repair continuation, reassembly, identity logging, and verified calibration gaps as evidence requires.
5. Write a wholly new driver only if the shared BNO08x architecture proves unusable on real BNO086 hardware.
