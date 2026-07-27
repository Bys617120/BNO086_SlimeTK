# BNO086 Desktop Validation Purchase List

Updated: 2026-07-27

This list is for the first USB-powered BNO086 + nRF52840 validation platform. **BNO085 and ESP32 are not acceptable substitutes for the final tracker.** Prices are indicative and should be confirmed on the product page before the user places an order.

## Required items

| Priority | Item | Recommended specification | Qty. | Typical budget | Link |
|---|---|---|---:|---:|---|
| P0 | BNO086 breakout module | BNO086, 3.3 V, I2C, INT/RST, Qwiic or 2.54 mm pins | 2 | about CNY 226 | [Verified Taobao listing, item 784660761291](https://item.taobao.com/item.htm?id=784660761291) |
| P0 | nRF52840 tracker development board | ProMicro nRF52840 / nice!nano-compatible board, USB and exposed I2C/SPI/GPIO/SWD | 2–3 | CNY 70–180 | [Taobao search](https://s.taobao.com/search?q=ProMicro%20nRF52840%20nice%20nano) |
| P0 | nRF52840 receiver board | nRF52840 USB Dongle or a second compatible nRF52840 board suitable for SlimeNRF Receiver | 1–2 | CNY 40–120 | [Taobao search](https://s.taobao.com/search?q=nRF52840%20USB%20Dongle) |
| P1 | SWD debugger | Nordic-compatible CMSIS-DAP or J-Link; required when UF2/USB recovery is insufficient | 1 | CNY 40–180 | [Taobao search](https://s.taobao.com/search?q=CMSIS-DAP%20nRF52840) |
| P0 | Qwiic cable | JST-SH 1.0 mm, 4 pin, same-direction, 100–200 mm | 2–4 | CNY 10–25 | [Taobao search](https://s.taobao.com/search?q=Qwiic%204P%201.0mm%20%E8%BF%9E%E6%8E%A5%E7%BA%BF) |
| P0 | Breadboard | 830 tie-points, normal-quality contacts | 1–2 | CNY 10–25 | [Taobao search](https://s.taobao.com/search?q=830%E5%AD%94%20%E9%9D%A2%E5%8C%85%E6%9D%BF) |
| P0 | Jumper-wire set | male-male and male-female, 20 cm | 1 set each | CNY 10–25 | [Taobao search](https://s.taobao.com/search?q=%E6%9D%9C%E9%82%A6%E7%BA%BF%20%E5%85%AC%E5%AF%B9%E5%85%AC%20%E5%85%AC%E5%AF%B9%E6%AF%8D) |
| P0 | USB data cable | match the selected nRF52840 tracker/receiver boards, confirmed data-capable | 2–3 | CNY 10–35 | [Taobao search](https://s.taobao.com/search?q=USB%20Type-C%20%E6%95%B0%E6%8D%AE%E7%BA%BF) |
| P1 | USB logic analyzer | 8 channel, 24 MHz, Saleae-compatible, with test clips | 1 | CNY 20–45 | [Taobao search](https://s.taobao.com/search?q=24M%208%E9%80%9A%E9%81%93%20USB%20%E9%80%BB%E8%BE%91%E5%88%86%E6%9E%90%E4%BB%AA) |
| P1 | Digital multimeter | DC voltage/current, continuity, resistance | 1 | CNY 50–150 | [Taobao search](https://s.taobao.com/search?q=%E6%95%B0%E5%AD%97%E4%B8%87%E7%94%A8%E8%A1%A8%20%E8%87%AA%E5%8A%A8%E9%87%8F%E7%A8%8B) |
| P1 | Passive-component pack | 2.2 kΩ, 4.7 kΩ, 10 kΩ resistors; 0.1 µF, 1 µF, 10 µF capacitors | 1 set | CNY 15–35 | [Taobao search](https://s.taobao.com/search?q=%E7%94%B5%E9%98%BB%E7%94%B5%E5%AE%B9%E5%85%83%E4%BB%B6%E5%8C%85) |
| P1 | Grabber/test-hook leads | small hooks suitable for 2.54 mm pins and logic analyzer | 1 set | CNY 10–25 | [Taobao search](https://s.taobao.com/search?q=%E9%80%BB%E8%BE%91%E5%88%86%E6%9E%90%E4%BB%AA%20%E6%B5%8B%E8%AF%95%E9%92%A9) |

## Optional high-confidence reference

- [SparkFun SEN-22857 through LCSC global sourcing](https://so.szlcsc.com/global.html?k=SEN-22857), about CNY 316 before possible tax/fees. Buy only if an official reference module is needed to cross-check a low-cost compatible board.
- [BNO086 bare IC through LCSC global sourcing](https://so.szlcsc.com/global.html?k=BNO086). Do not buy for the first validation round because it requires an LGA PCB and assembly process.

## Suggested order

For the most economical first round, buy two BNO086 compatible breakout modules, two nRF52840 tracker boards, and one nRF52840 receiver board, plus one set of the remaining tools. Budget must be recalculated from the selected nRF board and debugger listings before ordering.

## Do not buy yet

- BNO085 modules or listings that allow the seller to substitute BNO085.
- ESP32 boards for the final tracker; existing ESP32 hardware may be retained only as an optional comparison tool.
- Listings mixing BNO055/BNO080/BNO085/BNO086 whose displayed price belongs to the cheapest variant.
- Bare BNO086 LGA chips, LiPo batteries, charging boards, voltage translators, final PCB power components, or the BNO086 development kit.
