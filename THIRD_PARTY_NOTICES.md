# Third-Party Notices and Source Attribution

This repository contains project-written research, plans, and future implementation work. Third-party material is either referenced by source or represented as a Git submodule so its provenance and license remain clear.

## SlimeVR Tracker ESP

- Project: SlimeVR Tracker ESP Firmware
- Source: https://github.com/SlimeVR/SlimeVR-Tracker-ESP
- Pinned commit: `5e680f7cb0912a2de28574fba3530c4bcd99a959`
- License: dual licensed under Apache License 2.0 or MIT License, as stated by the upstream repository.
- Use here: upstream baseline and implementation reference, represented by the `01_Firmware_Source/SlimeVR-Tracker-ESP-Upstream` Git submodule.

The upstream copyright and license files remain inside that submodule. Modifications derived from it must continue to comply with the selected upstream license.

## SlimeNRF Tracker and Receiver

- Tracker project: https://github.com/SlimeVR/SlimeVR-Tracker-nRF
- Pinned tracker commit: `aa93e5c815b0c236121edc39946bd43afb35bbe7`
- Receiver project: https://github.com/SlimeVR/SlimeVR-Tracker-nRF-Receiver
- Pinned receiver commit: `e3d66d5dbf70db47fe0e854fb0b00599bf2c20b3`
- License: each repository states dual licensing under MIT or Apache-2.0,
  except where individual files state otherwise.
- Use here: final nRF52840 Tracker/ESB Receiver firmware baselines, represented
  by Git submodules under `08_nRF_Firmware_Source/`.

The Nordic nRF Connect SDK and Zephyr dependencies brought in through `west`
remain separate third-party components with their own licenses. Installed SDKs,
toolchains, and generated dependency workspaces are not redistributed by this
repository.

## SlimeVR documentation

- Project: SlimeVR Docs Site
- Source repository: https://github.com/SlimeVR/SlimeVR-Docs-Site
- Published documentation: https://docs.slimevr.dev/
- License: MIT License; upstream copyright notice identifies SlimeVR.
- Use here: workflow, component, firmware configuration, schematic, enclosure, and DIY-construction references.

Project-written summaries link to the original pages. They should not be interpreted as replacing the official documentation.

## CEVA / Hillcrest BNO08x and SH-2 documentation

- CEVA BNO 9-Axis IMU product page: https://www.ceva-ip.com/product/bno-9-axis-imu/
- BNO08x Datasheet: https://www.ceva-ip.com/wp-content/uploads/BNO080_085-Datasheet.pdf
- BNO085/BNO086 Product Brief: https://www.ceva-ip.com/wp-content/uploads/BNO080_085-Product-Brief.pdf
- SH-2 Reference Manual: https://www.ceva-ip.com/wp-content/uploads/SH-2-Reference-Manual.pdf
- SH-2 SHTP Reference Manual: https://www.ceva-ip.com/wp-content/uploads/SH-2-SHTP-Reference-Manual.pdf
- SHTP trusted mirror used during research: https://docs.sparkfun.com/SparkFun_VR_IMU_Breakout_BNO086_QWIIC/assets/component_documentation/Sensor-Hub-Transport-Protocol.pdf

Use here: electrical requirements, device identification, feature configuration, SH-2 reports, fixed-point formats, quaternion fields, SHTP transport, reset, timing, and error handling.

The original PDF files and locally extracted full text are intentionally excluded from this public repository. Obtain documents from the linked rights holder or trusted provider and comply with their terms.

## SparkFun BNO086 reference hardware

- Product/hookup guide: https://docs.sparkfun.com/SparkFun_VR_IMU_Breakout_BNO086_QWIIC/introduction/
- Product identifier: SEN-22857
- Use here: reference breakout electrical design, connection guidance, and cross-validation option.

No SparkFun hardware design files are copied into this repository at the current stage.

## Community hardware references

The knowledge base discusses these projects as engineering references. No claim is made that their licenses automatically apply to this repository, and files must not be copied from them without checking the license and attribution requirements of the exact revision used.

- SlimeVR CheeseCake: https://github.com/Sorakage033/SlimeVR-CheeseCake
- meowCarrier: https://github.com/Shine-Bright-Meow/meowCarrier
- Hyperion BNO/BMI PCB Case: https://github.com/Shine-Bright-Meow/SlimeVR-Hyperion-BMI-BNO-PCB-Case
- Flexible BNO085 Case: https://github.com/ShoryuKyzan/SlimeVR-Flexible-Case
- QuantumSlimes V4: https://github.com/Quantum-Red/QuantumSlimes/releases/tag/V4

## Trademarks and affiliation

SlimeVR, BNO086, CEVA, Hillcrest Labs, SparkFun, Qwiic, Espressif, ESP32, and other names may be trademarks of their respective owners. Their use identifies compatibility targets or sources and does not imply endorsement or official affiliation.
