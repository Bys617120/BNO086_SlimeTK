# Zephyr I2C/GPIO Adapter Design

## Confirmed SHTP I2C behavior

The adapter follows *Sensor Hub Transport Protocol* 1000-3535 v1.10:

- A host read starts only after BNO086 asserts active-low HINT.
- One HINT assertion corresponds to one transfer.
- Every I2C transfer ends with STOP. Repeated starts to the BNO086 address are
  not supported.
- The host reads the configured maximum transfer size in a single operation.
  The hub pads bytes beyond the current cargo fragment with zeroes.
- Header length is the number of cargo-plus-header bytes still remaining at the
  start of that transfer, not necessarily the number physically requested.
- If the cargo does not fit, BNO086 asserts HINT again. The next transfer sets
  the continuation bit, keeps the channel, and increments that channel's
  sequence number.

This means the adapter must not copy the common Arduino pattern of reading a
four-byte header and then issuing one or more additional reads for the payload.

## First adapter boundary

`bno086_zephyr_i2c` owns Zephyr-specific operations only:

- `i2c_read_dt` and `i2c_write_dt`, each as an independent transaction;
- logical active-low HINT sampling through `gpio_pin_get_dt`;
- optional active-low reset and boot GPIO setup;
- bounded maximum read-transfer configuration;
- hardware reset pulse timing.

SHTP parsing, padding removal, continuation reassembly, sequence validation,
and transmit sequence counters remain in the portable protocol/transport
layers.

## Initial limits

- Default prototype address: `0x4A`; `0x4B` remains supported by changing the
  devicetree `reg` value.
- Initial maximum read transfer: 128 bytes until the real startup advertisement
  is captured. This is a conservative prototype value, not a claimed BNO086
  advertised limit.
- The ProMicro compile overlay reuses existing `int0-gpios` for HINT. Reset and
  BOOT pins are intentionally not assigned until the tracker PCB pinout is
  frozen.

## Hardware acceptance requirement

The final value for maximum read/write cargo and transfer length must come from
the verified BNO086 startup advertisement. The driver must log the advertisement
and reject values larger than its fixed buffers instead of silently truncating.
