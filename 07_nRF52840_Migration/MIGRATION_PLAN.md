# BNO086 + nRF52840 Migration Plan

Decision time: 2026-07-27 14:04:20 CST (UTC+08:00)

## Mandatory requirements

- Final IMU: BNO086.
- Final tracker MCU: nRF52840.
- Final transport: SlimeNRF ESB through a dedicated USB Receiver.
- BNO085 and ESP32 are reference-only and cannot replace final components.
- Tracker and Receiver firmware must be reproducibly buildable from pinned
  official upstream revisions.

## Reusable completed work

- CEVA SHTP/SH-2 document index and protocol mapping.
- Existing BNO08x driver audit from SlimeVR Tracker ESP.
- Twenty-three host protocol tests and golden vectors in `06_Protocol_Tests/`.
- ESP32 build baseline, retained only as historical evidence and an optional
  BNO086 behavior comparison platform.

## Phase 1: Freeze SlimeNRF upstreams

- Pin `SlimeVR-Tracker-nRF` and `SlimeVR-Tracker-nRF-Receiver` commits.
- Record Zephyr/NCS, west, compiler, CMake and Python requirements.
- Confirm licenses and add upstream attribution without copying copyrighted
  material without provenance.

Acceptance: clean source checkouts and exact revision records exist.

## Phase 2: Reproducible baseline builds

- Install the Nordic/Zephyr toolchain and required VS Code extensions.
- Build one official nRF52840 tracker target.
- Build one official nRF52840 receiver target.
- Record binaries, memory use, hashes and build commands.

Acceptance: both unmodified upstream firmware images build twice reproducibly.

## Phase 3: BNO086 integration design

- Map SlimeNRF sensor, fusion, timing, status and packet interfaces.
- Define BNO086 module boundaries for device, SH-2 reports, SHTP transport and
  Zephyr I2C/SPI/GPIO adapters.
- Convert Python golden vectors into C tests or Zephyr `native_sim` tests.
- Define diagnostic counters and log records before hardware interaction.

Acceptance: interfaces and tests can be reviewed without BNO086 hardware.

## Phase 4: Driver implementation

- Implement reset/startup advertisement handling and Product ID capture.
- Implement Set Feature report `0x29` and signed Q14 quaternion decoding.
- Implement continuation reassembly, per-channel sequences, timeouts and
  recovery.
- Register BNO086 in SlimeNRF using server IMU ID 7.

Acceptance: host/native tests pass and target firmware compiles warning-free.

## Phase 5: Hardware validation

- Connect a verified BNO086 module to an nRF52840 development board.
- Validate voltage, I2C/SPI, INT, RST, startup, identity and report rate.
- Capture raw traffic and compare it against golden vectors.
- Verify Tracker -> Receiver -> SlimeVR Server pose output.

Acceptance: stable 100 Hz quaternion output and automatic recovery are proven
on real BNO086 hardware.

## Phase 6: Product hardware

- Design the low-power tracker PCB and dedicated receiver PCB.
- Validate antenna clearance, ESB range, multi-tracker concurrency, battery
  protection, charging, thermal behavior and long-duration operation.

Acceptance: engineering samples pass electrical, radio, motion and safety tests.

## Immediate next task

Freeze the official SlimeNRF Tracker and Receiver source revisions, audit their
licenses/dependencies, and establish the nRF52840/Zephyr toolchain baseline.
