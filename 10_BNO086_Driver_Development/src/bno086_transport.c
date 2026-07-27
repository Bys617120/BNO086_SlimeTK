/*
 * MIT License
 * Copyright (c) 2026 BNO086_SlimeTK contributors
 */
#include "bno086_transport.h"

#include <string.h>

int bno086_transport_init(struct bno086_transport *transport,
			  const struct bno086_bus *bus, uint32_t timeout_ms)
{
	if (transport == NULL || bus == NULL || bus->read_transfer == NULL)
		return BNO086_PROTOCOL_INVALID_ARGUMENT;

	transport->bus = *bus;
	memset(transport->next_tx_sequence, 0,
	       sizeof(transport->next_tx_sequence));
	return bno086_shtp_reassembler_init(&transport->reassembler, timeout_ms);
}

void bno086_transport_reset(struct bno086_transport *transport,
			    bool clear_sequences)
{
	if (transport == NULL)
		return;
	bno086_shtp_reassembler_reset(&transport->reassembler, clear_sequences);
	if (clear_sequences)
		memset(transport->next_tx_sequence, 0,
		       sizeof(transport->next_tx_sequence));
}

int bno086_transport_poll(struct bno086_transport *transport, uint32_t now_ms,
			  struct bno086_shtp_message *message)
{
	if (transport == NULL || message == NULL)
		return BNO086_PROTOCOL_INVALID_ARGUMENT;

	size_t transfer_size = 0u;
	int status = transport->bus.read_transfer(
		transport->bus.context, transport->transfer,
		sizeof(transport->transfer), &transfer_size);
	if (status == BNO086_TRANSPORT_NO_DATA) {
		if (bno086_shtp_reassembler_expire(&transport->reassembler,
						   now_ms))
			return BNO086_PROTOCOL_TIMEOUT;
		return status;
	}
	if (status != BNO086_PROTOCOL_OK) {
		bno086_transport_reset(transport, false);
		return BNO086_TRANSPORT_BUS_ERROR;
	}
	if (transfer_size > sizeof(transport->transfer)) {
		bno086_transport_reset(transport, false);
		return BNO086_PROTOCOL_INVALID_LENGTH;
	}

	return bno086_shtp_reassembler_feed(
		&transport->reassembler, transport->transfer, transfer_size, now_ms,
		message);
}

int bno086_transport_write(struct bno086_transport *transport, uint8_t channel,
			   const uint8_t *cargo, size_t cargo_length)
{
	if (transport == NULL || transport->bus.write_transfer == NULL)
		return BNO086_PROTOCOL_INVALID_ARGUMENT;

	size_t transfer_size = 0u;
	uint8_t sequence = transport->next_tx_sequence[channel];
	int status = bno086_shtp_build_transfer(
		transport->transfer, sizeof(transport->transfer), channel, sequence,
		cargo, cargo_length, &transfer_size);
	if (status != BNO086_PROTOCOL_OK)
		return status;

	status = transport->bus.write_transfer(
		transport->bus.context, transport->transfer, transfer_size);
	if (status != BNO086_PROTOCOL_OK)
		return BNO086_TRANSPORT_BUS_ERROR;

	transport->next_tx_sequence[channel] = (uint8_t)(sequence + 1u);
	return BNO086_PROTOCOL_OK;
}
