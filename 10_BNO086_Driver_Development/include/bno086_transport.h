/*
 * MIT License
 * Copyright (c) 2026 BNO086_SlimeTK contributors
 */
#ifndef BNO086_TRANSPORT_H
#define BNO086_TRANSPORT_H

#include "bno086_protocol.h"

#include <stddef.h>
#include <stdint.h>

#define BNO086_SHTP_TRANSFER_CAPACITY \
	(BNO086_SHTP_HEADER_SIZE + BNO086_SHTP_REASSEMBLY_CAPACITY)

enum bno086_transport_status {
	BNO086_TRANSPORT_NO_DATA = 2,
	BNO086_TRANSPORT_BUS_ERROR = -9,
};

typedef int (*bno086_bus_read_transfer_fn)(void *context, uint8_t *output,
					   size_t capacity,
					   size_t *transfer_size);

struct bno086_bus {
	void *context;
	bno086_bus_read_transfer_fn read_transfer;
};

struct bno086_transport {
	struct bno086_bus bus;
	struct bno086_shtp_reassembler reassembler;
	uint8_t transfer[BNO086_SHTP_TRANSFER_CAPACITY];
};

int bno086_transport_init(struct bno086_transport *transport,
			  const struct bno086_bus *bus, uint32_t timeout_ms);

void bno086_transport_reset(struct bno086_transport *transport,
			    bool clear_sequences);

int bno086_transport_poll(struct bno086_transport *transport, uint32_t now_ms,
			  struct bno086_shtp_message *message);

#endif
