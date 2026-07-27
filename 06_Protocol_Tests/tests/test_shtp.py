import pathlib
import sys
import unittest


sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bno086_protocol.shtp import (  # noqa: E402
    LengthError,
    ReassemblyError,
    SHTPReassembler,
    SequenceError,
    build_shtp_packet,
    parse_shtp_header,
)


class SHTPHeaderTests(unittest.TestCase):
    def test_parse_complete_header(self):
        header = parse_shtp_header(bytes((0x0A, 0x00, 0x02, 0x7F)))
        self.assertEqual(header.length, 10)
        self.assertEqual(header.remaining_cargo_length, 6)
        self.assertEqual(header.channel, 2)
        self.assertEqual(header.sequence, 0x7F)
        self.assertFalse(header.continuation)

    def test_parse_continuation_preserves_flag(self):
        header = parse_shtp_header(bytes((0x09, 0x80, 0x03, 0x80)))
        self.assertEqual(header.length, 9)
        self.assertTrue(header.continuation)

    def test_short_and_reserved_headers_are_rejected(self):
        with self.assertRaises(LengthError):
            parse_shtp_header(b"\x04\x00\x02")
        with self.assertRaises(LengthError):
            parse_shtp_header(b"\xFF\xFF\x02\x00")
        with self.assertRaises(LengthError):
            parse_shtp_header(b"\x03\x00\x02\x00")

    def test_builder_golden_vector(self):
        packet = build_shtp_packet(2, 5, b"\xF9\x00")
        self.assertEqual(packet, b"\x06\x00\x02\x05\xF9\x00")

    def test_builder_validates_ranges(self):
        with self.assertRaises(ValueError):
            build_shtp_packet(256, 0, b"")
        with self.assertRaises(ValueError):
            build_shtp_packet(0, -1, b"")
        with self.assertRaises(LengthError):
            build_shtp_packet(0, 0, b"abc", remaining_cargo_length=2)


class SHTPReassemblyTests(unittest.TestCase):
    def setUp(self):
        self.reassembler = SHTPReassembler(timeout_seconds=0.1)

    def test_complete_packet(self):
        packet = build_shtp_packet(2, 10, b"hello")
        message = self.reassembler.feed_transfer(packet, now=1.0)
        self.assertIsNotNone(message)
        self.assertEqual(message.cargo, b"hello")
        self.assertEqual(message.first_sequence, 10)
        self.assertEqual(message.last_sequence, 10)

    def test_three_transfer_continuation(self):
        first = build_shtp_packet(
            3, 20, b"abc", remaining_cargo_length=9
        )
        second = build_shtp_packet(
            3, 21, b"def", continuation=True, remaining_cargo_length=6
        )
        third = build_shtp_packet(
            3, 22, b"ghi", continuation=True, remaining_cargo_length=3
        )

        self.assertIsNone(self.reassembler.feed_transfer(first, now=1.00))
        self.assertIsNone(self.reassembler.feed_transfer(second, now=1.01))
        message = self.reassembler.feed_transfer(third, now=1.02)
        self.assertEqual(message.cargo, b"abcdefghi")
        self.assertEqual((message.first_sequence, message.last_sequence), (20, 22))

    def test_per_channel_sequences_are_independent(self):
        self.reassembler.feed_transfer(build_shtp_packet(2, 254, b"a"), now=1.0)
        self.reassembler.feed_transfer(build_shtp_packet(3, 40, b"b"), now=1.0)
        self.reassembler.feed_transfer(build_shtp_packet(2, 255, b"c"), now=1.0)
        self.reassembler.feed_transfer(build_shtp_packet(2, 0, b"d"), now=1.0)
        self.reassembler.feed_transfer(build_shtp_packet(3, 41, b"e"), now=1.0)

    def test_duplicate_and_missing_sequence_resync(self):
        self.reassembler.feed_transfer(build_shtp_packet(2, 10, b"a"), now=1.0)
        with self.assertRaises(SequenceError):
            self.reassembler.feed_transfer(build_shtp_packet(2, 10, b"b"), now=1.0)
        message = self.reassembler.feed_transfer(
            build_shtp_packet(2, 11, b"recovered"), now=1.0
        )
        self.assertEqual(message.cargo, b"recovered")

        with self.assertRaises(SequenceError):
            self.reassembler.feed_transfer(build_shtp_packet(2, 13, b"gap"), now=1.0)

    def test_truncated_complete_packet_starts_pending_then_times_out(self):
        truncated = bytes((0x09, 0x00, 0x02, 0x01)) + b"ab"
        self.assertIsNone(self.reassembler.feed_transfer(truncated, now=1.0))
        self.assertTrue(self.reassembler.has_pending_cargo)
        self.assertFalse(self.reassembler.expire(1.05))
        self.assertTrue(self.reassembler.expire(1.11))
        self.assertFalse(self.reassembler.has_pending_cargo)

    def test_oversized_physical_transfer_is_rejected(self):
        malformed = bytes((0x06, 0x00, 0x02, 0x01)) + b"abc"
        with self.assertRaises(LengthError):
            self.reassembler.feed_transfer(malformed, now=1.0)

    def test_continuation_requires_flag_channel_and_length(self):
        first = build_shtp_packet(2, 1, b"ab", remaining_cargo_length=5)
        self.assertIsNone(self.reassembler.feed_transfer(first, now=1.0))
        with self.assertRaises(ReassemblyError):
            self.reassembler.feed_transfer(
                build_shtp_packet(3, 1, b"c", continuation=True), now=1.01
            )

        self.reassembler.reset(clear_sequences=True)
        self.reassembler.feed_transfer(first, now=2.0)
        with self.assertRaises(ReassemblyError):
            self.reassembler.feed_transfer(
                build_shtp_packet(2, 2, b"cde"), now=2.01
            )

        self.reassembler.reset(clear_sequences=True)
        self.reassembler.feed_transfer(first, now=3.0)
        with self.assertRaises(LengthError):
            self.reassembler.feed_transfer(
                build_shtp_packet(
                    2, 2, b"cde", continuation=True, remaining_cargo_length=4
                ),
                now=3.01,
            )

    def test_orphan_continuation_is_rejected_and_recovery_works(self):
        orphan = build_shtp_packet(2, 5, b"x", continuation=True)
        with self.assertRaises(ReassemblyError):
            self.reassembler.feed_transfer(orphan, now=1.0)
        message = self.reassembler.feed_transfer(
            build_shtp_packet(2, 6, b"ok"), now=1.1
        )
        self.assertEqual(message.cargo, b"ok")

    def test_automatic_timeout_error_then_recovery(self):
        first = build_shtp_packet(2, 1, b"ab", remaining_cargo_length=4)
        self.reassembler.feed_transfer(first, now=1.0)
        continuation = build_shtp_packet(
            2, 2, b"cd", continuation=True, remaining_cargo_length=2
        )
        with self.assertRaises(ReassemblyError):
            self.reassembler.feed_transfer(continuation, now=1.2)
        message = self.reassembler.feed_transfer(
            build_shtp_packet(2, 2, b"fresh"), now=1.21
        )
        self.assertEqual(message.cargo, b"fresh")


if __name__ == "__main__":
    unittest.main()
