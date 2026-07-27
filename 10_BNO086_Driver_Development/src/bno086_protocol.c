/*
 * MIT License
 * Copyright (c) 2026 BNO086_SlimeTK contributors
 */
#include "bno086_protocol.h"

#include <math.h>
#include <string.h>

static uint16_t read_le16(const uint8_t *data)
{
	return (uint16_t)data[0] | ((uint16_t)data[1] << 8);
}

static uint32_t read_le32(const uint8_t *data)
{
	return (uint32_t)data[0] | ((uint32_t)data[1] << 8) |
	       ((uint32_t)data[2] << 16) | ((uint32_t)data[3] << 24);
}

static void write_le16(uint8_t *data, uint16_t value)
{
	data[0] = (uint8_t)value;
	data[1] = (uint8_t)(value >> 8);
}

static void write_le32(uint8_t *data, uint32_t value)
{
	data[0] = (uint8_t)value;
	data[1] = (uint8_t)(value >> 8);
	data[2] = (uint8_t)(value >> 16);
	data[3] = (uint8_t)(value >> 24);
}

int bno086_shtp_parse_header(const uint8_t *data, size_t size,
			     struct bno086_shtp_header *header)
{
	if (data == NULL || header == NULL)
		return BNO086_PROTOCOL_INVALID_ARGUMENT;
	if (size < BNO086_SHTP_HEADER_SIZE)
		return BNO086_PROTOCOL_INVALID_LENGTH;

	uint16_t encoded_length = read_le16(data);
	if (encoded_length == UINT16_MAX)
		return BNO086_PROTOCOL_INVALID_LENGTH;

	uint16_t length = encoded_length & 0x7fffu;
	if (length < BNO086_SHTP_HEADER_SIZE ||
	    length > BNO086_SHTP_MAX_ENCODED_LENGTH)
		return BNO086_PROTOCOL_INVALID_LENGTH;

	header->length = length;
	header->channel = data[2];
	header->sequence = data[3];
	header->continuation = (encoded_length & 0x8000u) != 0u;
	return BNO086_PROTOCOL_OK;
}

int bno086_shtp_build_transfer(uint8_t *output, size_t capacity,
			       uint8_t channel, uint8_t sequence,
			       const uint8_t *cargo, size_t cargo_length,
			       size_t *transfer_size)
{
	if (output == NULL || transfer_size == NULL ||
	    (cargo == NULL && cargo_length != 0u))
		return BNO086_PROTOCOL_INVALID_ARGUMENT;
	if (cargo_length >
	    BNO086_SHTP_MAX_ENCODED_LENGTH - BNO086_SHTP_HEADER_SIZE)
		return BNO086_PROTOCOL_INVALID_LENGTH;

	size_t total_length = BNO086_SHTP_HEADER_SIZE + cargo_length;
	if (total_length > capacity)
		return BNO086_PROTOCOL_BUFFER_TOO_SMALL;

	write_le16(output, (uint16_t)total_length);
	output[2] = channel;
	output[3] = sequence;
	if (cargo_length > 0u)
		memcpy(&output[BNO086_SHTP_HEADER_SIZE], cargo, cargo_length);
	*transfer_size = total_length;
	return BNO086_PROTOCOL_OK;
}

int bno086_shtp_trim_i2c_read(const uint8_t *read_buffer, size_t read_size,
			      size_t *transfer_size)
{
	if (read_buffer == NULL || transfer_size == NULL)
		return BNO086_PROTOCOL_INVALID_ARGUMENT;
	if (read_size < BNO086_SHTP_HEADER_SIZE)
		return BNO086_PROTOCOL_INVALID_LENGTH;

	uint16_t encoded_length = read_le16(read_buffer);
	if (encoded_length == 0u) {
		*transfer_size = 0u;
		return BNO086_PROTOCOL_NO_DATA;
	}

	size_t remaining_length = encoded_length & 0x7fffu;
	if (remaining_length < BNO086_SHTP_HEADER_SIZE)
		remaining_length = BNO086_SHTP_HEADER_SIZE;
	*transfer_size = remaining_length < read_size ? remaining_length
						      : read_size;
	return BNO086_PROTOCOL_OK;
}

static void clear_pending(struct bno086_shtp_reassembler *reassembler)
{
	reassembler->pending = false;
	reassembler->total_length = 0u;
	reassembler->received_length = 0u;
}

int bno086_shtp_reassembler_init(struct bno086_shtp_reassembler *reassembler,
				 uint32_t timeout_ms)
{
	if (reassembler == NULL || timeout_ms == 0u)
		return BNO086_PROTOCOL_INVALID_ARGUMENT;

	memset(reassembler, 0, sizeof(*reassembler));
	reassembler->timeout_ms = timeout_ms;
	return BNO086_PROTOCOL_OK;
}

void bno086_shtp_reassembler_reset(
	struct bno086_shtp_reassembler *reassembler, bool clear_sequences)
{
	if (reassembler == NULL)
		return;

	clear_pending(reassembler);
	if (clear_sequences) {
		memset(reassembler->sequence_seen, 0,
		       sizeof(reassembler->sequence_seen));
		memset(reassembler->next_sequence, 0,
		       sizeof(reassembler->next_sequence));
	}
}

bool bno086_shtp_reassembler_expire(
	struct bno086_shtp_reassembler *reassembler, uint32_t now_ms)
{
	if (reassembler == NULL || !reassembler->pending)
		return false;

	if ((uint32_t)(now_ms - reassembler->last_activity_ms) <
	    reassembler->timeout_ms)
		return false;

	clear_pending(reassembler);
	return true;
}

static int accept_sequence(struct bno086_shtp_reassembler *reassembler,
			   uint8_t channel, uint8_t sequence)
{
	bool seen = reassembler->sequence_seen[channel];
	uint8_t expected = reassembler->next_sequence[channel];

	reassembler->sequence_seen[channel] = true;
	reassembler->next_sequence[channel] = (uint8_t)(sequence + 1u);
	if (seen && sequence != expected) {
		clear_pending(reassembler);
		return BNO086_PROTOCOL_SEQUENCE_ERROR;
	}
	return BNO086_PROTOCOL_OK;
}

static void set_message(struct bno086_shtp_message *message,
			const struct bno086_shtp_reassembler *reassembler)
{
	message->channel = reassembler->channel;
	message->first_sequence = reassembler->first_sequence;
	message->last_sequence = reassembler->last_sequence;
	message->cargo = reassembler->buffer;
	message->cargo_length = reassembler->received_length;
}

int bno086_shtp_reassembler_feed(
	struct bno086_shtp_reassembler *reassembler, const uint8_t *transfer,
	size_t transfer_size, uint32_t now_ms,
	struct bno086_shtp_message *message)
{
	if (reassembler == NULL || transfer == NULL || message == NULL)
		return BNO086_PROTOCOL_INVALID_ARGUMENT;

	memset(message, 0, sizeof(*message));
	struct bno086_shtp_header header;
	int status = bno086_shtp_parse_header(transfer, transfer_size, &header);
	if (status != BNO086_PROTOCOL_OK)
		return status;

	size_t chunk_length = transfer_size - BNO086_SHTP_HEADER_SIZE;
	size_t declared_remaining = header.length - BNO086_SHTP_HEADER_SIZE;
	if (chunk_length > declared_remaining) {
		clear_pending(reassembler);
		return BNO086_PROTOCOL_INVALID_LENGTH;
	}

	if (reassembler->pending &&
	    bno086_shtp_reassembler_expire(reassembler, now_ms))
		return BNO086_PROTOCOL_TIMEOUT;

	if (reassembler->pending && header.channel != reassembler->channel) {
		clear_pending(reassembler);
		return BNO086_PROTOCOL_REASSEMBLY_ERROR;
	}

	status = accept_sequence(reassembler, header.channel, header.sequence);
	if (status != BNO086_PROTOCOL_OK)
		return status;

	if (!reassembler->pending) {
		if (header.continuation)
			return BNO086_PROTOCOL_REASSEMBLY_ERROR;
		if (declared_remaining > sizeof(reassembler->buffer))
			return BNO086_PROTOCOL_BUFFER_TOO_SMALL;

		reassembler->channel = header.channel;
		reassembler->first_sequence = header.sequence;
		reassembler->last_sequence = header.sequence;
		reassembler->total_length = declared_remaining;
		reassembler->received_length = chunk_length;
		if (chunk_length > 0u)
			memcpy(reassembler->buffer,
			       &transfer[BNO086_SHTP_HEADER_SIZE], chunk_length);

		if (chunk_length == declared_remaining) {
			set_message(message, reassembler);
			clear_pending(reassembler);
			return BNO086_PROTOCOL_OK;
		}

		reassembler->last_activity_ms = now_ms;
		reassembler->pending = true;
		return BNO086_PROTOCOL_INCOMPLETE;
	}

	size_t expected_remaining =
		reassembler->total_length - reassembler->received_length;
	if (!header.continuation) {
		clear_pending(reassembler);
		return BNO086_PROTOCOL_REASSEMBLY_ERROR;
	}
	if (declared_remaining != expected_remaining) {
		clear_pending(reassembler);
		return BNO086_PROTOCOL_INVALID_LENGTH;
	}

	if (chunk_length > 0u) {
		memcpy(&reassembler->buffer[reassembler->received_length],
		       &transfer[BNO086_SHTP_HEADER_SIZE], chunk_length);
	}
	reassembler->received_length += chunk_length;
	reassembler->last_sequence = header.sequence;
	reassembler->last_activity_ms = now_ms;
	if (chunk_length < declared_remaining)
		return BNO086_PROTOCOL_INCOMPLETE;

	set_message(message, reassembler);
	clear_pending(reassembler);
	return BNO086_PROTOCOL_OK;
}

int bno086_sh2_build_product_id_request(uint8_t output[2])
{
	if (output == NULL)
		return BNO086_PROTOCOL_INVALID_ARGUMENT;
	output[0] = BNO086_SH2_PRODUCT_ID_REQUEST;
	output[1] = 0u;
	return BNO086_PROTOCOL_OK;
}

int bno086_sh2_parse_product_id_response(const uint8_t *report, size_t size,
					 struct bno086_product_id *product)
{
	if (report == NULL || product == NULL)
		return BNO086_PROTOCOL_INVALID_ARGUMENT;
	if (size != 16u)
		return BNO086_PROTOCOL_INVALID_LENGTH;
	if (report[0] != BNO086_SH2_PRODUCT_ID_RESPONSE)
		return BNO086_PROTOCOL_UNEXPECTED_REPORT;

	product->reset_cause = report[1];
	product->software_major = report[2];
	product->software_minor = report[3];
	product->software_part_number = read_le32(&report[4]);
	product->software_build_number = read_le32(&report[8]);
	product->software_patch = read_le16(&report[12]);
	product->reserved[0] = report[14];
	product->reserved[1] = report[15];
	return BNO086_PROTOCOL_OK;
}

int bno086_sh2_build_set_feature(uint8_t output[17], uint8_t report_id,
				 uint32_t report_interval_us, uint8_t feature_flags,
				 uint16_t change_sensitivity,
				 uint32_t batch_interval_us,
				 uint32_t sensor_specific_configuration)
{
	if (output == NULL)
		return BNO086_PROTOCOL_INVALID_ARGUMENT;

	output[0] = BNO086_SH2_SET_FEATURE_COMMAND;
	output[1] = report_id;
	output[2] = feature_flags;
	write_le16(&output[3], change_sensitivity);
	write_le32(&output[5], report_interval_us);
	write_le32(&output[9], batch_interval_us);
	write_le32(&output[13], sensor_specific_configuration);
	return BNO086_PROTOCOL_OK;
}

int bno086_sh2_parse_arvr_game_rotation_vector(
	const uint8_t *report, size_t size,
	struct bno086_quaternion_report *quaternion)
{
	if (report == NULL || quaternion == NULL)
		return BNO086_PROTOCOL_INVALID_ARGUMENT;
	if (size != 12u)
		return BNO086_PROTOCOL_INVALID_LENGTH;
	if (report[0] != BNO086_SH2_ARVR_STABILIZED_GAME_ROTATION_VECTOR)
		return BNO086_PROTOCOL_UNEXPECTED_REPORT;

	quaternion->sequence = report[1];
	quaternion->status = report[2];
	quaternion->delay = report[3];
	quaternion->raw_i = (int16_t)read_le16(&report[4]);
	quaternion->raw_j = (int16_t)read_le16(&report[6]);
	quaternion->raw_k = (int16_t)read_le16(&report[8]);
	quaternion->raw_real = (int16_t)read_le16(&report[10]);

	const float scale = 16384.0f;
	quaternion->i = quaternion->raw_i / scale;
	quaternion->j = quaternion->raw_j / scale;
	quaternion->k = quaternion->raw_k / scale;
	quaternion->real = quaternion->raw_real / scale;
	quaternion->source_norm = sqrtf(
		quaternion->i * quaternion->i +
		quaternion->j * quaternion->j +
		quaternion->k * quaternion->k +
		quaternion->real * quaternion->real);
	if (quaternion->source_norm == 0.0f)
		return BNO086_PROTOCOL_INVALID_VALUE;

	quaternion->i /= quaternion->source_norm;
	quaternion->j /= quaternion->source_norm;
	quaternion->k /= quaternion->source_norm;
	quaternion->real /= quaternion->source_norm;
	return BNO086_PROTOCOL_OK;
}
