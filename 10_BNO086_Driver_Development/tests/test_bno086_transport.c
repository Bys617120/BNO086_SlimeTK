/*
 * MIT License
 * Copyright (c) 2026 BNO086_SlimeTK contributors
 */
#include "bno086_transport.h"

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define FAKE_BUS_MAX_STEPS 12u

struct fake_bus_step {
	int status;
	const uint8_t *transfer;
	size_t transfer_size;
};

struct fake_bus {
	struct fake_bus_step steps[FAKE_BUS_MAX_STEPS];
	size_t step_count;
	size_t next_step;
	uint8_t last_write[BNO086_SHTP_TRANSFER_CAPACITY];
	size_t last_write_size;
	int write_status;
};

static int fake_bus_read(void *context, uint8_t *output, size_t capacity,
			 size_t *transfer_size)
{
	struct fake_bus *bus = context;
	if (bus == NULL || output == NULL || transfer_size == NULL)
		return BNO086_TRANSPORT_BUS_ERROR;
	if (bus->next_step >= bus->step_count)
		return BNO086_TRANSPORT_NO_DATA;

	const struct fake_bus_step *step = &bus->steps[bus->next_step++];
	if (step->status != BNO086_PROTOCOL_OK)
		return step->status;
	if (step->transfer_size > capacity) {
		*transfer_size = step->transfer_size;
		return BNO086_PROTOCOL_OK;
	}
	memcpy(output, step->transfer, step->transfer_size);
	*transfer_size = step->transfer_size;
	return BNO086_PROTOCOL_OK;
}

static int fake_bus_write(void *context, const uint8_t *transfer,
			  size_t transfer_size)
{
	struct fake_bus *bus = context;
	if (bus == NULL || transfer == NULL ||
	    transfer_size > sizeof(bus->last_write))
		return BNO086_TRANSPORT_BUS_ERROR;
	if (bus->write_status != BNO086_PROTOCOL_OK)
		return bus->write_status;
	memcpy(bus->last_write, transfer, transfer_size);
	bus->last_write_size = transfer_size;
	return BNO086_PROTOCOL_OK;
}

static void fake_bus_add(struct fake_bus *bus, int status,
			 const uint8_t *transfer, size_t transfer_size)
{
	assert(bus != NULL && bus->step_count < FAKE_BUS_MAX_STEPS);
	bus->steps[bus->step_count].status = status;
	bus->steps[bus->step_count].transfer = transfer;
	bus->steps[bus->step_count].transfer_size = transfer_size;
	bus->step_count++;
}

static void test_scripted_transfer_and_no_data(void)
{
	const uint8_t packet[] = {0x09, 0x00, 0x02, 0x0a,
				  'h',  'e',  'l',  'l',  'o'};
	struct fake_bus fake = {0};
	fake_bus_add(&fake, BNO086_PROTOCOL_OK, packet, sizeof(packet));
	struct bno086_bus bus = {.context = &fake,
				  .read_transfer = fake_bus_read,
				  .write_transfer = fake_bus_write};
	struct bno086_transport transport;
	struct bno086_shtp_message message;
	assert(bno086_transport_init(&transport, &bus, 100u) == 0);

	assert(bno086_transport_poll(&transport, 1000u, &message) == 0);
	assert(message.cargo_length == 5u);
	assert(memcmp(message.cargo, "hello", 5u) == 0);
	assert(bno086_transport_poll(&transport, 1001u, &message) ==
	       BNO086_TRANSPORT_NO_DATA);
}

static void test_writes_use_per_channel_sequences(void)
{
	struct fake_bus fake = {0};
	struct bno086_bus bus = {.context = &fake,
				  .read_transfer = fake_bus_read,
				  .write_transfer = fake_bus_write};
	struct bno086_transport transport;
	assert(bno086_transport_init(&transport, &bus, 100u) == 0);
	const uint8_t product_id[] = {0xf9u, 0x00u};

	assert(bno086_transport_write(&transport, 2u, product_id,
				       sizeof(product_id)) == 0);
	const uint8_t expected_first[] = {0x06u, 0x00u, 0x02u,
					  0x00u, 0xf9u, 0x00u};
	assert(fake.last_write_size == sizeof(expected_first));
	assert(memcmp(fake.last_write, expected_first,
		      sizeof(expected_first)) == 0);

	assert(bno086_transport_write(&transport, 2u, product_id,
				       sizeof(product_id)) == 0);
	assert(fake.last_write[3] == 1u);
	assert(bno086_transport_write(&transport, 3u, product_id,
				       sizeof(product_id)) == 0);
	assert(fake.last_write[3] == 0u);

	fake.write_status = -1;
	assert(bno086_transport_write(&transport, 2u, product_id,
				       sizeof(product_id)) ==
	       BNO086_TRANSPORT_BUS_ERROR);
	fake.write_status = 0;
	assert(bno086_transport_write(&transport, 2u, product_id,
				       sizeof(product_id)) == 0);
	assert(fake.last_write[3] == 2u);

	bno086_transport_reset(&transport, true);
	assert(bno086_transport_write(&transport, 2u, product_id,
				       sizeof(product_id)) == 0);
	assert(fake.last_write[3] == 0u);
}

static void test_truncation_timeout_and_recovery(void)
{
	const uint8_t first[] = {0x08, 0x00, 0x02, 0x01, 'a', 'b'};
	const uint8_t late_continuation[] = {0x06, 0x80, 0x02, 0x02, 'c', 'd'};
	const uint8_t fresh[] = {0x09, 0x00, 0x02, 0x02,
				 'f',  'r',  'e',  's',  'h'};
	struct fake_bus fake = {0};
	fake_bus_add(&fake, BNO086_PROTOCOL_OK, first, sizeof(first));
	fake_bus_add(&fake, BNO086_TRANSPORT_NO_DATA, NULL, 0u);
	fake_bus_add(&fake, BNO086_PROTOCOL_OK, late_continuation,
		     sizeof(late_continuation));
	fake_bus_add(&fake, BNO086_PROTOCOL_OK, fresh, sizeof(fresh));
	struct bno086_bus bus = {.context = &fake, .read_transfer = fake_bus_read};
	struct bno086_transport transport;
	struct bno086_shtp_message message;
	assert(bno086_transport_init(&transport, &bus, 100u) == 0);

	assert(bno086_transport_poll(&transport, 1000u, &message) ==
	       BNO086_PROTOCOL_INCOMPLETE);
	assert(bno086_transport_poll(&transport, 1050u, &message) ==
	       BNO086_TRANSPORT_NO_DATA);
	assert(bno086_transport_poll(&transport, 1100u, &message) ==
	       BNO086_PROTOCOL_TIMEOUT);
	assert(bno086_transport_poll(&transport, 1101u, &message) == 0);
	assert(memcmp(message.cargo, "fresh", 5u) == 0);
}

static void test_bus_error_discards_partial_cargo(void)
{
	const uint8_t first[] = {0x08, 0x00, 0x03, 0x10, 'a', 'b'};
	const uint8_t fresh[] = {0x06, 0x00, 0x03, 0x11, 'o', 'k'};
	struct fake_bus fake = {0};
	fake_bus_add(&fake, BNO086_PROTOCOL_OK, first, sizeof(first));
	fake_bus_add(&fake, -42, NULL, 0u);
	fake_bus_add(&fake, BNO086_PROTOCOL_OK, fresh, sizeof(fresh));
	struct bno086_bus bus = {.context = &fake, .read_transfer = fake_bus_read};
	struct bno086_transport transport;
	struct bno086_shtp_message message;
	assert(bno086_transport_init(&transport, &bus, 100u) == 0);

	assert(bno086_transport_poll(&transport, 2000u, &message) ==
	       BNO086_PROTOCOL_INCOMPLETE);
	assert(bno086_transport_poll(&transport, 2001u, &message) ==
	       BNO086_TRANSPORT_BUS_ERROR);
	assert(!transport.reassembler.pending);
	assert(bno086_transport_poll(&transport, 2002u, &message) == 0);
	assert(memcmp(message.cargo, "ok", 2u) == 0);
}

static void test_no_data_poll_expires_partial_cargo(void)
{
	const uint8_t first[] = {0x08, 0x00, 0x05, 0x20, 'a', 'b'};
	const uint8_t fresh[] = {0x06, 0x00, 0x05, 0x21, 'o', 'k'};
	struct fake_bus fake = {0};
	fake_bus_add(&fake, BNO086_PROTOCOL_OK, first, sizeof(first));
	fake_bus_add(&fake, BNO086_TRANSPORT_NO_DATA, NULL, 0u);
	fake_bus_add(&fake, BNO086_PROTOCOL_OK, fresh, sizeof(fresh));
	struct bno086_bus bus = {.context = &fake, .read_transfer = fake_bus_read};
	struct bno086_transport transport;
	struct bno086_shtp_message message;
	assert(bno086_transport_init(&transport, &bus, 100u) == 0);

	assert(bno086_transport_poll(&transport, 4000u, &message) ==
	       BNO086_PROTOCOL_INCOMPLETE);
	assert(bno086_transport_poll(&transport, 4100u, &message) ==
	       BNO086_PROTOCOL_TIMEOUT);
	assert(bno086_transport_poll(&transport, 4101u, &message) == 0);
	assert(memcmp(message.cargo, "ok", 2u) == 0);
}

static void test_reset_clears_sequence_state(void)
{
	const uint8_t first[] = {0x05, 0x00, 0x04, 0x70, 'a'};
	const uint8_t after_reset[] = {0x05, 0x00, 0x04, 0x01, 'b'};
	struct fake_bus fake = {0};
	fake_bus_add(&fake, BNO086_PROTOCOL_OK, first, sizeof(first));
	fake_bus_add(&fake, BNO086_PROTOCOL_OK, after_reset, sizeof(after_reset));
	struct bno086_bus bus = {.context = &fake, .read_transfer = fake_bus_read};
	struct bno086_transport transport;
	struct bno086_shtp_message message;
	assert(bno086_transport_init(&transport, &bus, 100u) == 0);

	assert(bno086_transport_poll(&transport, 3000u, &message) == 0);
	bno086_transport_reset(&transport, true);
	assert(bno086_transport_poll(&transport, 3001u, &message) == 0);
	assert(message.cargo_length == 1u && message.cargo[0] == 'b');
}

int main(void)
{
	test_scripted_transfer_and_no_data();
	test_writes_use_per_channel_sequences();
	test_truncation_timeout_and_recovery();
	test_bus_error_discards_partial_cargo();
	test_no_data_poll_expires_partial_cargo();
	test_reset_clears_sequence_state();
	puts("BNO086 fake bus transport tests: PASS");
	return 0;
}
