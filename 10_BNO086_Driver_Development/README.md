# BNO086 Driver Development

Purpose: develop first-party, hardware-independent BNO086 SHTP/SH-2 protocol
code before integrating it into the editable SlimeNRF Tracker workspace.

The final runtime target is nRF52840 with Zephyr. Code in this directory must
remain free of host-only dependencies so it can be reused by the firmware.

## Current milestone

- Tracker and Receiver upstream baselines compile.
- The C protocol layer implements strict SHTP header parsing, fixed-buffer
  continuation reassembly, per-channel sequence validation, timeout recovery,
  Product ID request/response handling, Set Feature encoding, and Q14
  quaternion parsing.
- A hardware-independent transport wrapper and scripted fake bus exercise
  truncation, no-data polling, timeout, bus-error, reset, and recovery paths.
- The first Zephyr adapter performs single-transaction I2C reads/writes,
  active-low HINT gating, padding removal, and optional reset/BOOT GPIO setup.
- Host-side C tests use the same golden vectors as `06_Protocol_Tests/`.

## Host validation

```bash
cc -std=c11 -Wall -Wextra -Werror -pedantic \
  -I10_BNO086_Driver_Development/include \
  10_BNO086_Driver_Development/src/bno086_protocol.c \
  10_BNO086_Driver_Development/tests/test_bno086_protocol.c \
  -lm -o /tmp/bno086_protocol_test && /tmp/bno086_protocol_test

cc -std=c11 -Wall -Wextra -Werror -pedantic \
  -I10_BNO086_Driver_Development/include \
  10_BNO086_Driver_Development/src/bno086_protocol.c \
  10_BNO086_Driver_Development/src/bno086_transport.c \
  10_BNO086_Driver_Development/tests/test_bno086_transport.c \
  -lm -o /tmp/bno086_transport_test && /tmp/bno086_transport_test
```

The reassembler owns a 512-byte cargo buffer and performs no dynamic
allocation. A completed message points into that buffer and remains valid until
the next reassembler feed or reset operation.

## Integration rule

Do not copy the ESP32 Arduino transport into nRF firmware. Its behavior is a
reference only. The nRF implementation must use Zephyr I2C/GPIO APIs and must
correctly handle SHTP continuation, channel sequence numbers, reset recovery,
and bounded buffers.

See `DRIVER_ARCHITECTURE.md` for the integration decision and staged plan.
See `ZEPHYR_I2C_DESIGN.md` for the official SHTP I2C transaction model and
the first nRF52840 adapter boundary.
See `ZEPHYR_ADAPTER_BASELINE.md` for the reproducible NCS v3.1.1 compile result
and `integration/SlimeNRF_BNO086_sources.cmake` for the temporary Tracker
source wiring.

## License and references

Original code in this directory is MIT licensed as part of this repository.
Protocol behavior is implemented from the CEVA/Hillcrest documents indexed in
`03_Protocol_Documents/SOURCE_INDEX.md`. No third-party driver source is copied.
