/*
 * MIT License
 * Copyright (c) 2026 BNO086_SlimeTK contributors
 */
#include "bno086_zephyr_i2c.h"

#include <zephyr/kernel.h>

static int configure_optional_output(const struct gpio_dt_spec *gpio)
{
	if (gpio->port == NULL)
		return BNO086_PROTOCOL_OK;
	if (!gpio_is_ready_dt(gpio))
		return BNO086_TRANSPORT_BUS_ERROR;
	return gpio_pin_configure_dt(gpio, GPIO_OUTPUT_INACTIVE) == 0
		       ? BNO086_PROTOCOL_OK
		       : BNO086_TRANSPORT_BUS_ERROR;
}

static int zephyr_i2c_read_transfer(void *context, uint8_t *output,
				    size_t capacity, size_t *transfer_size)
{
	struct bno086_zephyr_i2c *adapter = context;
	if (adapter == NULL || output == NULL || transfer_size == NULL)
		return BNO086_PROTOCOL_INVALID_ARGUMENT;
	if (capacity < adapter->max_read_transfer)
		return BNO086_PROTOCOL_BUFFER_TOO_SMALL;

	int hint_asserted = gpio_pin_get_dt(&adapter->hint);
	if (hint_asserted < 0)
		return BNO086_TRANSPORT_BUS_ERROR;
	if (hint_asserted == 0)
		return BNO086_TRANSPORT_NO_DATA;

	if (i2c_read_dt(&adapter->i2c, output,
			adapter->max_read_transfer) != 0)
		return BNO086_TRANSPORT_BUS_ERROR;

	return bno086_shtp_trim_i2c_read(
		output, adapter->max_read_transfer, transfer_size);
}

static int zephyr_i2c_write_transfer(void *context, const uint8_t *transfer,
				     size_t transfer_size)
{
	struct bno086_zephyr_i2c *adapter = context;
	if (adapter == NULL || transfer == NULL)
		return BNO086_PROTOCOL_INVALID_ARGUMENT;
	return i2c_write_dt(&adapter->i2c, transfer, transfer_size) == 0
		       ? BNO086_PROTOCOL_OK
		       : BNO086_TRANSPORT_BUS_ERROR;
}

int bno086_zephyr_i2c_init(struct bno086_zephyr_i2c *adapter,
			   const struct i2c_dt_spec *i2c,
			   const struct gpio_dt_spec *hint,
			   const struct gpio_dt_spec *reset,
			   const struct gpio_dt_spec *boot,
			   size_t max_read_transfer,
			   struct bno086_bus *bus)
{
	if (adapter == NULL || i2c == NULL || hint == NULL || bus == NULL ||
	    max_read_transfer < BNO086_SHTP_HEADER_SIZE ||
	    max_read_transfer > BNO086_SHTP_TRANSFER_CAPACITY)
		return BNO086_PROTOCOL_INVALID_ARGUMENT;
	if (!i2c_is_ready_dt(i2c) || !gpio_is_ready_dt(hint))
		return BNO086_TRANSPORT_BUS_ERROR;

	adapter->i2c = *i2c;
	adapter->hint = *hint;
	adapter->reset = reset != NULL ? *reset : (struct gpio_dt_spec){0};
	adapter->boot = boot != NULL ? *boot : (struct gpio_dt_spec){0};
	adapter->max_read_transfer = max_read_transfer;

	if (gpio_pin_configure_dt(&adapter->hint, GPIO_INPUT) != 0)
		return BNO086_TRANSPORT_BUS_ERROR;
	int status = configure_optional_output(&adapter->boot);
	if (status != BNO086_PROTOCOL_OK)
		return status;
	status = configure_optional_output(&adapter->reset);
	if (status != BNO086_PROTOCOL_OK)
		return status;

	bus->context = adapter;
	bus->read_transfer = zephyr_i2c_read_transfer;
	bus->write_transfer = zephyr_i2c_write_transfer;
	return BNO086_PROTOCOL_OK;
}

int bno086_zephyr_i2c_hardware_reset(struct bno086_zephyr_i2c *adapter,
				     uint32_t assert_ms,
				     uint32_t startup_ms)
{
	if (adapter == NULL || adapter->reset.port == NULL || assert_ms == 0u)
		return BNO086_PROTOCOL_INVALID_ARGUMENT;
	if (gpio_pin_set_dt(&adapter->reset, 1) != 0)
		return BNO086_TRANSPORT_BUS_ERROR;
	k_msleep(assert_ms);
	if (gpio_pin_set_dt(&adapter->reset, 0) != 0)
		return BNO086_TRANSPORT_BUS_ERROR;
	k_msleep(startup_ms);
	return BNO086_PROTOCOL_OK;
}
