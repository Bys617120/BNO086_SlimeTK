/*
 * MIT License
 * Copyright (c) 2026 BNO086_SlimeTK contributors
 */
#ifndef BNO086_ZEPHYR_I2C_H
#define BNO086_ZEPHYR_I2C_H

#include "bno086_transport.h"

#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/i2c.h>

struct bno086_zephyr_i2c {
	struct i2c_dt_spec i2c;
	struct gpio_dt_spec hint;
	struct gpio_dt_spec reset;
	struct gpio_dt_spec boot;
	size_t max_read_transfer;
};

int bno086_zephyr_i2c_init(struct bno086_zephyr_i2c *adapter,
			   const struct i2c_dt_spec *i2c,
			   const struct gpio_dt_spec *hint,
			   const struct gpio_dt_spec *reset,
			   const struct gpio_dt_spec *boot,
			   size_t max_read_transfer,
			   struct bno086_bus *bus);

int bno086_zephyr_i2c_hardware_reset(struct bno086_zephyr_i2c *adapter,
				     uint32_t assert_ms,
				     uint32_t startup_ms);

#endif
