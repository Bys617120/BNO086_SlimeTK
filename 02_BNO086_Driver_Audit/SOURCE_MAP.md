# BNO086 Source Map

All paths below are relative to `01_Firmware_Source/SlimeVR-Tracker-ESP-Upstream/`.

| Path | Role | BNO086 relevance |
|---|---|---|
| `README.md` | Official firmware compatibility statement | Lists `BNO085 & BNO086 (IMU_BNO085)` |
| `src/consts.h` | Sensor IDs and compile-time aliases | Defines `SensorTypeID::BNO086` and `IMU_BNO086 BNO086Sensor` |
| `src/sensors/bno080sensor.h` | SlimeVR BNO08x sensor classes | Contains base `BNO080Sensor`, `BNO085Sensor`, and `BNO086Sensor` |
| `src/sensors/bno080sensor.cpp` | Initialization, report selection, reading, error handling and network output | Has BNO086-specific conditions and an unresolved calibration TODO |
| `src/sensors/SensorBuilder.h` | Static/automatic sensor discovery and construction | Static `IMU_BNO086` can instantiate the class; auto-detection only checks `BNO085Sensor` |
| `src/sensors/SensorBuilder.cpp` | Runtime dynamic sensor construction | BNO086 case exists but is commented out |
| `src/sensors/sensor.cpp` | Sensor type names and common quaternion path | Maps `SensorTypeID::BNO086` to the string `BNO086` |
| `src/boards/boards_default.h` | Expands configured IMU into sensor descriptors | Allows the explicit `IMU_BNO086` type to enter the static construction path |
| `board-defaults.schema.json` | Allowed board configuration values | Explicitly allows `IMU_BNO086` |
| `scripts/preprocessor.py` | Converts board JSON into compiler definitions | Emits the configured IMU symbol without rewriting BNO086 to BNO085 |
| `src/debug.h` | BNO report mode and sampling settings | Enables AR/VR stabilization and uses a 10 ms sampling interval |
| `lib/bno080/BNO080.h` | SHTP/SH-2 constants, state and public API | Shared low-level implementation for all BNO08x variants |
| `lib/bno080/BNO080.cpp` | I2C/SPI transport, packet parsing and feature commands | No explicit BNO086 product validation; parses common BNO08x reports |
| `src/network/packets.h` | SlimeVR packet/error definitions | Reset codes are documented as originating from SH-2 |
| `src/sensors/SensorManager.cpp` | Sensor update and network-send scheduling | Calls BNO motion loop, then sends quaternion/acceleration data |

## Current data path

```text
BNO086
  -> I2C/SPI physical interface
  -> lib/bno080/BNO080.cpp (SHTP receive and SH-2 report parsing)
  -> src/sensors/bno080sensor.cpp (select quaternion and calibration state)
  -> Sensor::setFusedRotation()
  -> SensorManager::update()
  -> networkConnection.sendRotationData()
  -> SlimeVR Server
```

## Current report configuration

- Linear acceleration: report ID `0x04`, interval 10 ms.
- Magnetometer disabled: ARVR Stabilized Game Rotation Vector, report ID `0x29`, interval 10 ms.
- Magnetometer enabled: ARVR Stabilized Rotation Vector, report ID `0x28`, interval 10 ms.
- Stability classifier: interval 500 ms.
- Raw gyroscope: interval 1000 ms, used for temperature reporting.
