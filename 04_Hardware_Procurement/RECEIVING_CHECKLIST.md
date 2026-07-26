# BNO086 Incoming Inspection Checklist

Complete one record for every BNO086 module received.

## Order record

- [ ] Supplier and shop name recorded.
- [ ] Order link, order date, price, and quantity recorded.
- [ ] Seller confirmation that BNO085 substitution is not allowed saved.
- [ ] Package label and batch markings photographed.

## Visual inspection

- [ ] Front and back of the module photographed at high resolution.
- [ ] Sensor package marking photographed under good light/magnification.
- [ ] PCB model/revision, pin labels, and solder quality recorded.
- [ ] No missing components, solder bridges, cracked package, bent headers, or contamination.
- [ ] Module dimensions and connector orientation match the listing.

## Electrical inspection before MCU connection

- [ ] Confirm the module's permitted supply voltage from its own documentation/listing.
- [ ] Measure resistance between 3.3 V and GND before power-on; investigate any near-short.
- [ ] Power from a current-limited 3.3 V source when possible.
- [ ] Measure idle current and 3.3 V rail.
- [ ] Confirm SDA/SCL pull-ups and their target voltage.
- [ ] Do not connect any 5 V logic signal to BNO086 pins.

## Identity and communication inspection

- [ ] Capture the first startup and I2C traffic with the logic analyzer.
- [ ] Check default I2C address, expected to be 0x4B unless the address selection is changed.
- [ ] Read and save the product ID response, firmware version, part number, build number, and reset reason.
- [ ] Confirm stable INT behavior and repeatable reset/startup.
- [ ] Verify quaternion reports at the requested rate and save serial logs.
- [ ] Record whether the official SlimeVR `IMU_BNO085` path works unchanged with this physical BNO086.

## Acceptance decision

- [ ] Accepted as verified BNO086 sample.
- [ ] Quarantined: identity or electrical behavior uncertain.
- [ ] Rejected/return requested: wrong model, damaged, unstable, or inconsistent with listing.

Never approve a module as BNO086 from the product title alone. Final acceptance requires a combination of seller evidence, physical inspection, product-information reports, and functional testing.
