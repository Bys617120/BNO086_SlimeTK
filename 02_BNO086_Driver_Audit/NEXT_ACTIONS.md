# Next Actions

## Immediate software tasks

1. Create an independent firmware development copy from the locked upstream commit.
2. Add an English project README explaining that BNO086 is mandatory.
3. Install or provide a reproducible PlatformIO toolchain.
4. Add a dedicated test board configuration using `IMU_BNO086`, I2C address `0x4A`, INT, SDA and SCL pins.
5. Compile the unmodified explicit BNO086 configuration for the selected MCU.
6. Record binary size, warnings and compile failures.

## First code changes only if required

1. Enable dynamic construction of `BNO086Sensor` only if runtime auto-detection is needed.
2. Keep auto-detection disabled or conservative until verified product IDs are known.
3. Add clear BNO086 startup logging and capture complete product information.
4. Disable the unresolved BNO086 experimental calibration override by default.
5. Add host-side tests for SHTP headers, report parsing and quaternion conversion.

## Hardware-dependent tasks

1. Acquire at least two verified BNO086 samples.
2. Capture Product ID Response bytes and startup advertisement packets.
3. Verify 100 Hz ARVR Stabilized Game Rotation Vector output.
4. Test magnetometer-enabled and magnetometer-disabled behavior.
5. Measure cold-start reliability, I2C errors, reset recovery and long-duration stability.

## Exit criteria for this audit stage

- Important driver files and data flow are documented.
- Known BNO086 gaps are separated from assumptions.
- The next implementation starts with a reproducible compile test rather than an unnecessary rewrite.
