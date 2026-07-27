# BNO086 Host Protocol Tests

This directory contains hardware-independent validation for the SHTP and SH-2
messages needed by the BNO086 SlimeVR tracker. It is intentionally separate
from the ESP32 firmware so malformed packets and recovery behavior can be
tested safely before transport code is changed.

## Covered behavior

- SHTP four-byte header parsing and packet construction
- continuation reassembly and per-channel receive sequence tracking
- malformed lengths, truncation, channel changes, sequence gaps, and timeout
  recovery
- Product ID Request and Product ID Response encoding/decoding
- Set Feature Command encoding for report `0x29` at 100 Hz
- ARVR-Stabilized Game Rotation Vector decoding from signed Q14 values
- quaternion component order, sign extension, zero rejection, and normalization

The Product ID parser records the response fields but does **not** infer a chip
model. A model-identification rule requires captures from verified BNO086
hardware.

## Run

From the repository root:

```bash
python3 -m unittest discover -s 06_Protocol_Tests/tests -v
python3 -m compileall -q 06_Protocol_Tests
```

No third-party Python packages are required.

## References

- CEVA/Hillcrest, *Sensor Hub Transport Protocol*, document 1000-3535 v1.10.
- CEVA/Hillcrest, *SH-2 Reference Manual*, document 1000-3600.
- `03_Protocol_Documents/PROTOCOL_USAGE.md` for the project-specific mapping.
- The frozen SlimeVR Tracker ESP source and its SparkFun-derived BNO08x driver.

The protocol specifications remain third-party works and are not relicensed by
this repository. This test implementation is original project code under the
repository MIT License.
