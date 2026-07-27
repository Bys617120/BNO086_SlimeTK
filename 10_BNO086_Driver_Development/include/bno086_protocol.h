/*
 * MIT License
 * Copyright (c) 2026 BNO086_SlimeTK contributors
 */
#ifndef BNO086_PROTOCOL_H
#define BNO086_PROTOCOL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define BNO086_SHTP_HEADER_SIZE 4u
#define BNO086_SHTP_MAX_ENCODED_LENGTH 0x7ffeu
#define BNO086_SHTP_REASSEMBLY_CAPACITY 512u

#define BNO086_SH2_PRODUCT_ID_RESPONSE 0xf8u
#define BNO086_SH2_PRODUCT_ID_REQUEST 0xf9u
#define BNO086_SH2_SET_FEATURE_COMMAND 0xfdu
#define BNO086_SH2_ARVR_STABILIZED_GAME_ROTATION_VECTOR 0x29u

enum bno086_protocol_status {
	BNO086_PROTOCOL_NO_DATA = 2,
	BNO086_PROTOCOL_INCOMPLETE = 1,
	BNO086_PROTOCOL_OK = 0,
	BNO086_PROTOCOL_INVALID_ARGUMENT = -1,
	BNO086_PROTOCOL_INVALID_LENGTH = -2,
	BNO086_PROTOCOL_UNEXPECTED_REPORT = -3,
	BNO086_PROTOCOL_INVALID_VALUE = -4,
	BNO086_PROTOCOL_SEQUENCE_ERROR = -5,
	BNO086_PROTOCOL_REASSEMBLY_ERROR = -6,
	BNO086_PROTOCOL_TIMEOUT = -7,
	BNO086_PROTOCOL_BUFFER_TOO_SMALL = -8,
};

struct bno086_shtp_header {
	uint16_t length;
	uint8_t channel;
	uint8_t sequence;
	bool continuation;
};

struct bno086_shtp_message {
	uint8_t channel;
	uint8_t first_sequence;
	uint8_t last_sequence;
	const uint8_t *cargo;
	size_t cargo_length;
};

struct bno086_shtp_reassembler {
	uint32_t timeout_ms;
	uint32_t last_activity_ms;
	size_t total_length;
	size_t received_length;
	uint8_t channel;
	uint8_t first_sequence;
	uint8_t last_sequence;
	uint8_t next_sequence[256];
	bool sequence_seen[256];
	bool pending;
	uint8_t buffer[BNO086_SHTP_REASSEMBLY_CAPACITY];
};

struct bno086_product_id {
	uint8_t reset_cause;
	uint8_t software_major;
	uint8_t software_minor;
	uint32_t software_part_number;
	uint32_t software_build_number;
	uint16_t software_patch;
	uint8_t reserved[2];
};

struct bno086_quaternion_report {
	uint8_t sequence;
	uint8_t status;
	uint8_t delay;
	int16_t raw_i;
	int16_t raw_j;
	int16_t raw_k;
	int16_t raw_real;
	float i;
	float j;
	float k;
	float real;
	float source_norm;
};

int bno086_shtp_parse_header(const uint8_t *data, size_t size,
			     struct bno086_shtp_header *header);

int bno086_shtp_build_transfer(uint8_t *output, size_t capacity,
			       uint8_t channel, uint8_t sequence,
			       const uint8_t *cargo, size_t cargo_length,
			       size_t *transfer_size);

int bno086_shtp_trim_i2c_read(const uint8_t *read_buffer, size_t read_size,
			      size_t *transfer_size);

int bno086_shtp_reassembler_init(struct bno086_shtp_reassembler *reassembler,
				 uint32_t timeout_ms);

void bno086_shtp_reassembler_reset(
	struct bno086_shtp_reassembler *reassembler, bool clear_sequences);

bool bno086_shtp_reassembler_expire(
	struct bno086_shtp_reassembler *reassembler, uint32_t now_ms);

int bno086_shtp_reassembler_feed(
	struct bno086_shtp_reassembler *reassembler, const uint8_t *transfer,
	size_t transfer_size, uint32_t now_ms,
	struct bno086_shtp_message *message);

int bno086_sh2_build_product_id_request(uint8_t output[2]);

int bno086_sh2_parse_product_id_response(const uint8_t *report, size_t size,
					 struct bno086_product_id *product);

int bno086_sh2_build_set_feature(uint8_t output[17], uint8_t report_id,
				 uint32_t report_interval_us, uint8_t feature_flags,
				 uint16_t change_sensitivity,
				 uint32_t batch_interval_us,
				 uint32_t sensor_specific_configuration);

int bno086_sh2_parse_arvr_game_rotation_vector(
	const uint8_t *report, size_t size,
	struct bno086_quaternion_report *quaternion);

#endif
