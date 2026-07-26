# Protocol Source Index

Research date: `2026-07-27`

## Authority levels

- **A - Primary:** direct CEVA publication URL.
- **B - Trusted mirror:** original CEVA/Hillcrest document hosted by a recognized BNO086 hardware/documentation provider.

## Frozen documents

| Local file | Document identity | Revision / date | Pages | Authority | Source | Project use |
|---|---|---:|---:|---|---|---|
| `PDF/BNO080_085-Datasheet.pdf` | BNO08X Datasheet, document 1000-3927 | v1.17 / 2023 | 59 | A | [CEVA PDF](https://www.ceva-ip.com/wp-content/uploads/BNO080_085-Datasheet.pdf) | BNO086 electrical, pin, interface, timing, reset, power, and product-feature requirements. The document explicitly covers BNO085/BNO086. |
| `PDF/BNO080_085-Product-Brief.pdf` | BNO085/BNO086 9-Axis System in Package IMU | 05/2023 publication content; PDF generated 2024-01 | 2 | A | [CEVA PDF](https://www.ceva-ip.com/wp-content/uploads/BNO080_085-Product-Brief.pdf) | High-level BNO086 feature and compatibility claims; not sufficient alone for implementation. |
| `PDF/SH-2-Reference-Manual.pdf` | SH-2 Reference Manual, document 1000-3625 | v1.9 / June 2021 | 95 | A | [CEVA PDF](https://www.ceva-ip.com/wp-content/uploads/SH-2-Reference-Manual.pdf) | Product ID, commands, feature configuration, report IDs, fixed-point formats, quaternion fields, calibration, reset, and errors. |
| `PDF/SH-2-SHTP-Reference-Manual.pdf` | SH-2 SHTP Reference Manual, document 1000-3600 | v1.6 / 2017 | 8 | A | [CEVA PDF](https://www.ceva-ip.com/wp-content/uploads/SH-2-SHTP-Reference-Manual.pdf) | SH-2-specific SHTP channel assignments, advertisements, report-length tags, device reset channel, and timestamp use. |
| `PDF/Sensor-Hub-Transport-Protocol.pdf` | Sensor Hub Transport Protocol, document 1000-3535 | v1.10 / 2021-06-10 | 20 | B | [SparkFun BNO086 documentation mirror](https://docs.sparkfun.com/SparkFun_VR_IMU_Breakout_BNO086_QWIIC/assets/component_documentation/Sensor-Hub-Transport-Protocol.pdf) | Authoritative protocol semantics for the 4-byte header, continuation, per-channel sequence numbers, transfer limits, advertisements, HINT, I2C, SPI, UART, and error responses. |

## Product facts fixed by these documents

- The BNO08X data sheet defines the family as BNO085/BNO086.
- BNO086 is described as a drop-in replacement for BNO085 with identical pinout and software feature set.
- BNO086 adds 14-bit accelerometer fusion, reduced idle-state power, and Interactive Calibration.
- These compatibility statements justify testing the existing BNO08x implementation first, but do not prove that the current SlimeVR transport handles every valid SHTP packet.

## Source caveat

The filenames of the CEVA data sheet and product brief retain legacy `BNO080_085` naming. The rendered document content explicitly names BNO086, so the files are relevant primary sources for this project.
