# BNO086 Driver Audit Findings

Baseline commit: `5e680f7cb0912a2de28574fba3530c4bcd99a959`

Audit date: `2026-07-27`

## Compatibility verdict

The firmware contains a substantial BNO08x driver and an explicit `BNO086Sensor` class. A completely new driver is **not justified yet**. The correct first implementation is to compile and run the existing explicit `IMU_BNO086` path, then repair verified gaps.

The current source should be described as **partial explicit BNO086 support with legacy BNO085 compatibility routing**, not fully proven BNO086 support.

## Verified findings

### 1. Explicit BNO086 types already exist

- `SensorTypeID::BNO086` is defined.
- `IMU_BNO086` expands to `BNO086Sensor`.
- `BNO086Sensor` derives from the common BNO08x implementation and preserves the BNO086 sensor type.
- The board configuration schema accepts `IMU_BNO086`.

Consequence: a board configured explicitly with `IMU_BNO086` should enter the static construction path and log/report itself as BNO086.

### 2. Automatic detection cannot identify BNO086 correctly

- `BNO080Sensor::checkPresent()` returns `SensorTypeID::BNO085` whenever a BNO device responds on the bus.
- The automatic detection list includes `BNO085Sensor`, not `BNO086Sensor`.
- The runtime `SensorTypeID::BNO086` construction case is commented out.

Consequence: `IMU_AUTO` cannot distinguish BNO080, BNO085 and BNO086. A BNO086 detected automatically will be treated as BNO085. The first prototype must use explicit `IMU_BNO086` configuration.

### 3. Product information is read but not used for model validation

The low-level driver reads:

- software major/minor version;
- software part number;
- build number;
- patch version.

However, it only checks for a Product ID Response and does not map the returned identity to BNO080/BNO085/BNO086.

Consequence: hardware-in-the-loop testing must capture the real BNO086 response. A future identification table may be required, but it cannot be written reliably without verified BNO086 samples or official identity values.

### 4. Common SH-2 report support is already present

The driver implements the reports needed by SlimeVR, including:

- Game Rotation Vector;
- Rotation Vector;
- ARVR Stabilized Game Rotation Vector;
- ARVR Stabilized Rotation Vector;
- Linear Acceleration;
- raw accelerometer, gyroscope and magnetometer;
- stability classifier;
- calibration status and reset/error information.

Consequence: if BNO086 maintains the common BNO08x SH-2 report format, most of the functional driver can be retained.

### 5. BNO086 calibration behavior is unresolved

The BNO086 branch contains `TODO: Find default flags for BNO086` and currently sends the same calibration flags used for BNO085 when the experimental acceleration-calibration option is enabled.

Consequence: do not enable or rely on the experimental calibration override until the BNO086 default flags are confirmed from documentation or hardware responses.

### 6. The SHTP continuation bit is ignored

The transport clears bit 15 of the packet length and explicitly ignores whether the packet continues a previous packet. The receive buffer is limited to 128 bytes; excess bytes are discarded.

Consequence: normal small rotation-vector reports should fit, but large advertisement, FRS or diagnostic responses may be truncated or mishandled. This is a robustness gap and must be covered by protocol tests before claiming a new production-quality BNO086 driver.

### 7. I2C is the mature path; SPI integration is incomplete at the SlimeVR wrapper level

The low-level library implements SPI, but `BNO080Sensor::motionSetup()` currently calls the I2C `begin()` function directly. The static builder can create SPI interfaces for some boards, but the BNO wrapper does not select `beginSPI()`.

Consequence: the first BNO086 prototype should use I2C. SPI requires a deliberate wrapper/interface implementation and separate testing.

### 8. Current target rate is 100 Hz

The wrapper requests reports every 10 ms. The low-level library converts this value to 10,000 microseconds in the Set Feature Command.

Consequence: the initial validation target is 100 Hz. Claims about 200 Hz or higher require configuration changes and measured bus/CPU/network performance.

## Primary risks

1. A physical BNO086 may communicate successfully but still be mislabeled unless explicit configuration is used.
2. BNO086-specific product identity and calibration defaults are not documented in the source.
3. SHTP continuation and oversized packet handling are incomplete.
4. The wrapper assumes I2C even though the library contains SPI code.
5. There are no dedicated BNO08x protocol unit tests in the current `test/` directory.
6. Compilation of `IMU_BNO086` has not yet been demonstrated in this workspace because PlatformIO is not installed.

## Decision

- Use **explicit `IMU_BNO086` over I2C** for the first build.
- Do not use `IMU_AUTO` for BNO086 validation.
- Do not create a new driver before compiling and testing the existing path.
- Prepare a separate development copy; never edit the locked upstream baseline.
- Add tests around SHTP framing, product identity, Set Feature Command and quaternion parsing before major transport changes.
