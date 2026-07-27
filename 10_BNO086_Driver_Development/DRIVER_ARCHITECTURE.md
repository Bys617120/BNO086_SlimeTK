# BNO086 nRF52840 Driver Architecture

## Integration decision

BNO086 is a sensor hub that emits an already fused quaternion. It is not a
drop-in replacement for the raw IMU drivers currently represented by
`sensor_imu_t`. Feeding its raw reports through VQF would discard the main
reason for selecting BNO086 and would not match the official SlimeVR BNO08x
behavior.

The Tracker integration will therefore add a dedicated integrated-fusion path:

```text
BNO086 I2C + INT/RST
  -> ZephyrBusAdapter
  -> SHTPTransport
  -> SH2Reports
  -> BNO086Sensor
  -> direct quaternion + linear acceleration
  -> existing orientation correction / ESB packet output
```

The normal raw-IMU-plus-VQF path remains unchanged for existing sensors.

## Report policy for the first prototype

- Transport: I2C at address `0x4A` first; support `0x4B` after basic bring-up.
- Orientation without magnetometer: AR/VR Stabilized Game Rotation Vector
  (`0x29`) at 100 Hz.
- Orientation with magnetometer: AR/VR Stabilized Rotation Vector (`0x28`) at
  100 Hz.
- Motion output: Linear Acceleration (`0x04`) at 100 Hz when needed by SlimeVR.
- Diagnostics: Product ID Response (`0xF8`), reset reports, command responses,
  calibration status, and error records.
- Product acceptance: never infer BNO086 from a seller title or I2C ACK. Store
  and log Product ID fields; final model mapping waits for verified hardware
  captures.

## Required layers

1. `protocol`: endian-safe, allocation-free SHTP and SH-2 parsing.
2. `transport`: bounded transfer reads, continuation reassembly, independent
   per-channel sequence tracking, timeout, and reset recovery.
3. `bus`: Zephyr I2C and GPIO handling for INT, RST, BOOT, startup timing, and
   bus errors.
4. `sensor`: feature configuration, report dispatch, quaternion normalization,
   accuracy state, temperature, linear acceleration, and power transitions.
5. `slimenrf_adapter`: direct-fusion branch in the Tracker sensor loop and
   `SVR_IMU_BNO086 = 7` reporting.

## Safety and correctness constraints

- No dynamic allocation in the steady-state data path.
- Every wire length is checked before field access.
- `0xFFFF`, lengths below four bytes, oversized cargo, orphan continuations,
  sequence gaps, and channel changes during continuation are errors.
- An all-zero quaternion is rejected; valid quaternions are normalized before
  use.
- Reset clears partial cargo, sequence state, feature state, and stale output.
- The driver must not block indefinitely waiting for INT or I2C.

## Staged implementation

1. Port stateless protocol encoders/parsers and golden-vector tests to C.
2. Add fixed-buffer SHTP continuation reassembly and per-channel sequences.
3. Add a fake bus test harness for reset, truncation, timeout, and recovery.
4. Implement the Zephyr I2C/GPIO adapter and devicetree binding/overlay.
5. Add BNO086 sensor-hub integration to the Tracker loop.
6. Build continuously for `promicro_uf2/nrf52840/i2c`.
7. Perform hardware acceptance at 50, 100, and 200 Hz after verified BNO086
   modules arrive.

## Primary references

- CEVA/Hillcrest, *Sensor Hub Transport Protocol*, document 1000-3535.
- CEVA/Hillcrest, *SH-2 SHTP Reference Manual*, document 1000-3600.
- CEVA/Hillcrest, *SH-2 Reference Manual*, document 1000-3625.
- CEVA, *BNO080/BNO085 Datasheet* v1.17, whose scope explicitly includes
  BNO086.
- SlimeVR Tracker ESP BNO08x implementation, used only as behavioral and
  integration reference under its MIT license.
