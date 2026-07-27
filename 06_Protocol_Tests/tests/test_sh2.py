import math
import pathlib
import struct
import sys
import unittest


sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bno086_protocol.sh2 import (  # noqa: E402
    ARVR_STABILIZED_GAME_ROTATION_VECTOR,
    ReportError,
    build_product_id_request,
    build_set_feature_command,
    parse_arvr_game_rotation_vector,
    parse_product_id_response,
)


class ProductIDTests(unittest.TestCase):
    def test_product_id_request_golden_vector(self):
        self.assertEqual(build_product_id_request(), b"\xF9\x00")

    def test_product_id_response_little_endian_fields(self):
        report = bytes((0xF8, 0x01, 0x02, 0x03)) + struct.pack(
            "<IIH2s", 0x12345678, 0x90ABCDEF, 0x1357, b"\xAA\x55"
        )
        product = parse_product_id_response(report)
        self.assertEqual(product.reset_cause, 1)
        self.assertEqual((product.software_major, product.software_minor), (2, 3))
        self.assertEqual(product.software_part_number, 0x12345678)
        self.assertEqual(product.software_build_number, 0x90ABCDEF)
        self.assertEqual(product.software_patch, 0x1357)
        self.assertEqual(product.reserved, b"\xAA\x55")

    def test_product_id_response_rejects_wrong_id_and_size(self):
        with self.assertRaises(ReportError):
            parse_product_id_response(bytes(16))
        with self.assertRaises(ReportError):
            parse_product_id_response(b"\xF8" + bytes(14))


class SetFeatureTests(unittest.TestCase):
    def test_100_hz_arvr_golden_vector(self):
        command = build_set_feature_command(
            ARVR_STABILIZED_GAME_ROTATION_VECTOR, 10_000
        )
        self.assertEqual(
            command,
            bytes.fromhex(
                "FD 29 00 00 00 10 27 00 00 00 00 00 00 00 00 00 00"
            ),
        )
        self.assertEqual(len(command), 17)

    def test_optional_fields_and_ranges(self):
        command = build_set_feature_command(
            0x29,
            0x01020304,
            feature_flags=0x05,
            change_sensitivity=0x0607,
            batch_interval_us=0x08090A0B,
            sensor_specific_configuration=0x0C0D0E0F,
        )
        self.assertEqual(
            command,
            bytes.fromhex(
                "FD 29 05 07 06 04 03 02 01 0B 0A 09 08 0F 0E 0D 0C"
            ),
        )
        with self.assertRaises(ValueError):
            build_set_feature_command(0x29, -1)


class QuaternionTests(unittest.TestCase):
    @staticmethod
    def make_report(i, j, k, real, sequence=7, status=3, delay=2):
        return bytes((0x29, sequence, status, delay)) + struct.pack(
            "<hhhh", i, j, k, real
        )

    def test_q14_sign_extension_and_component_order(self):
        report = self.make_report(8192, -8192, 4096, -4096)
        quaternion = parse_arvr_game_rotation_vector(report)
        self.assertEqual(
            (quaternion.raw_i, quaternion.raw_j, quaternion.raw_k, quaternion.raw_real),
            (8192, -8192, 4096, -4096),
        )
        self.assertEqual(
            (quaternion.i, quaternion.j, quaternion.k, quaternion.real),
            (0.5, -0.5, 0.25, -0.25),
        )
        self.assertEqual((quaternion.sequence, quaternion.status, quaternion.delay), (7, 3, 2))

    def test_normalized_quaternion_has_unit_length(self):
        quaternion = parse_arvr_game_rotation_vector(
            self.make_report(5000, -6000, 7000, 8000)
        )
        normalized = quaternion.normalized
        self.assertTrue(math.isclose(math.sqrt(sum(v * v for v in normalized)), 1.0))

    def test_identity_quaternion(self):
        quaternion = parse_arvr_game_rotation_vector(
            self.make_report(0, 0, 0, 16384)
        )
        self.assertEqual(quaternion.normalized, (0.0, 0.0, 0.0, 1.0))
        self.assertEqual(quaternion.source_norm, 1.0)

    def test_zero_wrong_report_and_truncation_are_rejected(self):
        with self.assertRaises(ReportError):
            parse_arvr_game_rotation_vector(self.make_report(0, 0, 0, 0))
        with self.assertRaises(ReportError):
            parse_arvr_game_rotation_vector(bytes((0x28,)) + bytes(11))
        with self.assertRaises(ReportError):
            parse_arvr_game_rotation_vector(bytes((0x29,)) + bytes(10))


if __name__ == "__main__":
    unittest.main()
