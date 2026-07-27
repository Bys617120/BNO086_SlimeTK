/*
 * MIT License
 * Copyright (c) 2026 BNO086_SlimeTK contributors
 */
#include "bno086_protocol.h"

#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static void test_shtp_header(void)
{
	const uint8_t complete[] = {0x0a, 0x00, 0x02, 0x7f};
	struct bno086_shtp_header header;
	assert(bno086_shtp_parse_header(complete, sizeof(complete), &header) == 0);
	assert(header.length == 10u);
	assert(header.channel == 2u);
	assert(header.sequence == 0x7fu);
	assert(!header.continuation);

	const uint8_t continued[] = {0x09, 0x80, 0x03, 0x80};
	assert(bno086_shtp_parse_header(continued, sizeof(continued), &header) == 0);
	assert(header.length == 9u);
	assert(header.continuation);

	const uint8_t reserved[] = {0xff, 0xff, 0x02, 0x00};
	const uint8_t too_short[] = {0x03, 0x00, 0x02, 0x00};
	assert(bno086_shtp_parse_header(complete, 3u, &header) < 0);
	assert(bno086_shtp_parse_header(reserved, sizeof(reserved), &header) < 0);
	assert(bno086_shtp_parse_header(too_short, sizeof(too_short), &header) < 0);
}

static void test_shtp_builder(void)
{
	uint8_t transfer[8];
	size_t transfer_size = 0u;
	const uint8_t cargo[] = {0xf9u, 0x00u};
	const uint8_t expected[] = {0x06u, 0x00u, 0x02u,
				    0x05u, 0xf9u, 0x00u};
	assert(bno086_shtp_build_transfer(transfer, sizeof(transfer), 2u, 5u,
					 cargo, sizeof(cargo),
					 &transfer_size) == 0);
	assert(transfer_size == sizeof(expected));
	assert(memcmp(transfer, expected, sizeof(expected)) == 0);
	assert(bno086_shtp_build_transfer(transfer, 5u, 2u, 5u, cargo,
					 sizeof(cargo), &transfer_size) ==
	       BNO086_PROTOCOL_BUFFER_TOO_SMALL);
}

static void test_shtp_i2c_padding_trim(void)
{
	const uint8_t padded[] = {0x06u, 0x00u, 0x02u, 0x01u,
				  0xf9u, 0x00u, 0x00u, 0x00u};
	size_t transfer_size = 0u;
	assert(bno086_shtp_trim_i2c_read(padded, sizeof(padded),
					  &transfer_size) == 0);
	assert(transfer_size == 6u);

	const uint8_t fragmented[] = {0x20u, 0x00u, 0x02u, 0x02u,
				      1u,    2u,    3u,    4u};
	assert(bno086_shtp_trim_i2c_read(fragmented, sizeof(fragmented),
					  &transfer_size) == 0);
	assert(transfer_size == sizeof(fragmented));

	const uint8_t null_header[4] = {0};
	assert(bno086_shtp_trim_i2c_read(null_header, sizeof(null_header),
					  &transfer_size) ==
	       BNO086_PROTOCOL_NO_DATA);
	assert(transfer_size == 0u);
}

static size_t build_transfer(uint8_t *output, uint8_t channel,
			     uint8_t sequence, bool continuation,
			     size_t remaining_cargo_length,
			     const uint8_t *chunk, size_t chunk_length)
{
	assert(output != NULL);
	assert(chunk_length <= remaining_cargo_length);
	assert(remaining_cargo_length + BNO086_SHTP_HEADER_SIZE <=
	       BNO086_SHTP_MAX_ENCODED_LENGTH);
	uint16_t encoded =
		(uint16_t)(remaining_cargo_length + BNO086_SHTP_HEADER_SIZE);
	if (continuation)
		encoded |= 0x8000u;
	output[0] = (uint8_t)encoded;
	output[1] = (uint8_t)(encoded >> 8);
	output[2] = channel;
	output[3] = sequence;
	if (chunk_length > 0u)
		memcpy(&output[BNO086_SHTP_HEADER_SIZE], chunk, chunk_length);
	return BNO086_SHTP_HEADER_SIZE + chunk_length;
}

static void test_shtp_reassembly(void)
{
	struct bno086_shtp_reassembler reassembler;
	struct bno086_shtp_message message;
	uint8_t transfer[32];
	assert(bno086_shtp_reassembler_init(&reassembler, 100u) == 0);

	size_t size = build_transfer(transfer, 2u, 10u, false, 5u,
				     (const uint8_t *)"hello", 5u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 1000u,
					     &message) == 0);
	assert(message.channel == 2u && message.first_sequence == 10u);
	assert(message.last_sequence == 10u && message.cargo_length == 5u);
	assert(memcmp(message.cargo, "hello", 5u) == 0);

	size = build_transfer(transfer, 3u, 20u, false, 9u,
			      (const uint8_t *)"abc", 3u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 2000u,
					     &message) ==
	       BNO086_PROTOCOL_INCOMPLETE);
	size = build_transfer(transfer, 3u, 21u, true, 6u,
			      (const uint8_t *)"def", 3u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 2010u,
					     &message) ==
	       BNO086_PROTOCOL_INCOMPLETE);
	size = build_transfer(transfer, 3u, 22u, true, 3u,
			      (const uint8_t *)"ghi", 3u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 2020u,
					     &message) == 0);
	assert(message.first_sequence == 20u && message.last_sequence == 22u);
	assert(message.cargo_length == 9u);
	assert(memcmp(message.cargo, "abcdefghi", 9u) == 0);
}

static void test_shtp_sequences(void)
{
	struct bno086_shtp_reassembler reassembler;
	struct bno086_shtp_message message;
	uint8_t transfer[16];
	assert(bno086_shtp_reassembler_init(&reassembler, 100u) == 0);

	const uint8_t cargo = 'a';
	const uint8_t channel2_sequences[] = {254u, 255u, 0u};
	for (size_t index = 0u; index < 3u; ++index) {
		size_t size = build_transfer(transfer, 2u,
					     channel2_sequences[index], false, 1u,
					     &cargo, 1u);
		assert(bno086_shtp_reassembler_feed(
			       &reassembler, transfer, size, 1000u, &message) == 0);
	}
	size_t size = build_transfer(transfer, 3u, 40u, false, 1u, &cargo, 1u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 1000u,
					     &message) == 0);
	size = build_transfer(transfer, 3u, 41u, false, 1u, &cargo, 1u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 1000u,
					     &message) == 0);

	size = build_transfer(transfer, 3u, 41u, false, 1u, &cargo, 1u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 1000u,
					     &message) ==
	       BNO086_PROTOCOL_SEQUENCE_ERROR);
	size = build_transfer(transfer, 3u, 42u, false, 1u, &cargo, 1u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 1000u,
					     &message) == 0);
}

static void test_shtp_reassembly_errors(void)
{
	struct bno086_shtp_reassembler reassembler;
	struct bno086_shtp_message message;
	uint8_t transfer[32];
	assert(bno086_shtp_reassembler_init(&reassembler, 100u) == 0);

	size_t size = build_transfer(transfer, 2u, 1u, false, 5u,
				     (const uint8_t *)"ab", 2u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 1000u,
					     &message) ==
	       BNO086_PROTOCOL_INCOMPLETE);
	size = build_transfer(transfer, 3u, 1u, true, 1u,
			      (const uint8_t *)"c", 1u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 1010u,
					     &message) ==
	       BNO086_PROTOCOL_REASSEMBLY_ERROR);

	bno086_shtp_reassembler_reset(&reassembler, true);
	size = build_transfer(transfer, 2u, 1u, false, 5u,
			      (const uint8_t *)"ab", 2u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 2000u,
					     &message) ==
	       BNO086_PROTOCOL_INCOMPLETE);
	size = build_transfer(transfer, 2u, 2u, false, 3u,
			      (const uint8_t *)"cde", 3u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 2010u,
					     &message) ==
	       BNO086_PROTOCOL_REASSEMBLY_ERROR);

	bno086_shtp_reassembler_reset(&reassembler, true);
	size = build_transfer(transfer, 2u, 1u, false, 5u,
			      (const uint8_t *)"ab", 2u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 2500u,
					     &message) ==
	       BNO086_PROTOCOL_INCOMPLETE);
	size = build_transfer(transfer, 2u, 2u, true, 4u,
			      (const uint8_t *)"cde", 3u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 2510u,
					     &message) ==
	       BNO086_PROTOCOL_INVALID_LENGTH);

	bno086_shtp_reassembler_reset(&reassembler, true);
	size = build_transfer(transfer, 2u, 5u, true, 1u,
			      (const uint8_t *)"x", 1u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 3000u,
					     &message) ==
	       BNO086_PROTOCOL_REASSEMBLY_ERROR);
	size = build_transfer(transfer, 2u, 6u, false, 2u,
			      (const uint8_t *)"ok", 2u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 3010u,
					     &message) == 0);

	transfer[0] = 0x06u;
	transfer[1] = 0x00u;
	transfer[2] = 4u;
	transfer[3] = 1u;
	memcpy(&transfer[4], "abc", 3u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, 7u, 4000u,
					     &message) ==
	       BNO086_PROTOCOL_INVALID_LENGTH);

	uint16_t oversized =
		(uint16_t)(BNO086_SHTP_REASSEMBLY_CAPACITY + 1u +
			   BNO086_SHTP_HEADER_SIZE);
	transfer[0] = (uint8_t)oversized;
	transfer[1] = (uint8_t)(oversized >> 8);
	transfer[2] = 5u;
	transfer[3] = 1u;
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, 4u, 5000u,
					     &message) ==
	       BNO086_PROTOCOL_BUFFER_TOO_SMALL);
}

static void test_shtp_timeout(void)
{
	struct bno086_shtp_reassembler reassembler;
	struct bno086_shtp_message message;
	uint8_t transfer[16];
	assert(bno086_shtp_reassembler_init(&reassembler, 100u) == 0);

	size_t size = build_transfer(transfer, 2u, 1u, false, 4u,
				     (const uint8_t *)"ab", 2u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 1000u,
					     &message) ==
	       BNO086_PROTOCOL_INCOMPLETE);
	assert(!bno086_shtp_reassembler_expire(&reassembler, 1099u));
	assert(bno086_shtp_reassembler_expire(&reassembler, 1100u));

	size = build_transfer(transfer, 2u, 2u, false, 5u,
			      (const uint8_t *)"fresh", 5u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 1101u,
					     &message) == 0);
	assert(memcmp(message.cargo, "fresh", 5u) == 0);

	bno086_shtp_reassembler_reset(&reassembler, true);
	size = build_transfer(transfer, 2u, 1u, false, 4u,
			      (const uint8_t *)"ab", 2u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 2000u,
					     &message) ==
	       BNO086_PROTOCOL_INCOMPLETE);
	size = build_transfer(transfer, 2u, 2u, true, 2u,
			      (const uint8_t *)"cd", 2u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 2100u,
					     &message) == BNO086_PROTOCOL_TIMEOUT);
	size = build_transfer(transfer, 2u, 2u, false, 2u,
			      (const uint8_t *)"ok", 2u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, 2101u,
					     &message) == 0);

	bno086_shtp_reassembler_reset(&reassembler, true);
	size = build_transfer(transfer, 2u, 1u, false, 4u,
			      (const uint8_t *)"ab", 2u);
	assert(bno086_shtp_reassembler_feed(&reassembler, transfer, size, UINT32_MAX - 50u,
					     &message) ==
	       BNO086_PROTOCOL_INCOMPLETE);
	assert(!bno086_shtp_reassembler_expire(&reassembler, 25u));
	assert(bno086_shtp_reassembler_expire(&reassembler, 50u));
}

static void test_product_id(void)
{
	uint8_t request[2];
	assert(bno086_sh2_build_product_id_request(request) == 0);
	assert(request[0] == 0xf9u && request[1] == 0u);

	const uint8_t response[] = {
		0xf8, 0x01, 0x02, 0x03, 0x78, 0x56, 0x34, 0x12,
		0xef, 0xcd, 0xab, 0x90, 0x57, 0x13, 0xaa, 0x55,
	};
	struct bno086_product_id product;
	assert(bno086_sh2_parse_product_id_response(response, sizeof(response),
						       &product) == 0);
	assert(product.reset_cause == 1u);
	assert(product.software_major == 2u && product.software_minor == 3u);
	assert(product.software_part_number == 0x12345678u);
	assert(product.software_build_number == 0x90abcdefu);
	assert(product.software_patch == 0x1357u);
	assert(product.reserved[0] == 0xaau && product.reserved[1] == 0x55u);
}

static void test_set_feature(void)
{
	uint8_t command[17];
	const uint8_t expected[] = {
		0xfd, 0x29, 0x00, 0x00, 0x00, 0x10, 0x27, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	};
	assert(bno086_sh2_build_set_feature(command, 0x29u, 10000u, 0u, 0u,
					       0u, 0u) == 0);
	assert(memcmp(command, expected, sizeof(expected)) == 0);
}

static void test_quaternion(void)
{
	const uint8_t report[] = {
		0x29, 0x07, 0x03, 0x02,
		0x00, 0x20, 0x00, 0xe0, 0x00, 0x10, 0x00, 0xf0,
	};
	struct bno086_quaternion_report quaternion;
	assert(bno086_sh2_parse_arvr_game_rotation_vector(
		       report, sizeof(report), &quaternion) == 0);
	assert(quaternion.raw_i == 8192);
	assert(quaternion.raw_j == -8192);
	assert(quaternion.raw_k == 4096);
	assert(quaternion.raw_real == -4096);
	float norm = sqrtf(quaternion.i * quaternion.i +
			   quaternion.j * quaternion.j +
			   quaternion.k * quaternion.k +
			   quaternion.real * quaternion.real);
	assert(fabsf(norm - 1.0f) < 0.00001f);

	const uint8_t zero[] = {0x29, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
	assert(bno086_sh2_parse_arvr_game_rotation_vector(
		       zero, sizeof(zero), &quaternion) ==
	       BNO086_PROTOCOL_INVALID_VALUE);
}

int main(void)
{
	test_shtp_header();
	test_shtp_builder();
	test_shtp_i2c_padding_trim();
	test_shtp_reassembly();
	test_shtp_sequences();
	test_shtp_reassembly_errors();
	test_shtp_timeout();
	test_product_id();
	test_set_feature();
	test_quaternion();
	puts("BNO086 C protocol tests: PASS");
	return 0;
}
