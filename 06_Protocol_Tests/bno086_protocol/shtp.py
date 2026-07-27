"""Minimal, strict SHTP framing and continuation reassembly."""

from dataclasses import dataclass
from typing import Dict, Optional


HEADER_SIZE = 4
MAX_ENCODED_LENGTH = 0x7FFE
INVALID_ENCODED_LENGTH = 0xFFFF


class ProtocolError(ValueError):
    """Base class for protocol validation errors."""


class LengthError(ProtocolError):
    """Raised when an SHTP length is invalid or inconsistent."""


class SequenceError(ProtocolError):
    """Raised when a channel's receive sequence is discontinuous."""


class ReassemblyError(ProtocolError):
    """Raised when a fragmented cargo cannot be reassembled safely."""


@dataclass(frozen=True)
class SHTPHeader:
    """Decoded SHTP transfer header.

    ``length`` includes the current four-byte header. For a fragmented cargo it
    describes the bytes remaining at the start of the current transfer, not
    necessarily the number of bytes physically present in this transfer.
    """

    length: int
    channel: int
    sequence: int
    continuation: bool = False

    @property
    def remaining_cargo_length(self) -> int:
        return self.length - HEADER_SIZE


@dataclass(frozen=True)
class SHTPMessage:
    """A completely received SHTP cargo."""

    channel: int
    first_sequence: int
    last_sequence: int
    cargo: bytes


def parse_shtp_header(data: bytes) -> SHTPHeader:
    """Parse and validate the first four bytes of an SHTP transfer."""

    if len(data) < HEADER_SIZE:
        raise LengthError(f"SHTP header needs 4 bytes, got {len(data)}")

    raw_length = data[0] | (data[1] << 8)
    if raw_length == INVALID_ENCODED_LENGTH:
        raise LengthError("SHTP length 0xFFFF is reserved")

    continuation = bool(raw_length & 0x8000)
    length = raw_length & 0x7FFF
    if length < HEADER_SIZE:
        raise LengthError(f"SHTP length must include a 4-byte header, got {length}")
    if length > MAX_ENCODED_LENGTH:
        raise LengthError(f"SHTP length exceeds protocol maximum: {length}")

    return SHTPHeader(
        length=length,
        channel=data[2],
        sequence=data[3],
        continuation=continuation,
    )


def build_shtp_packet(
    channel: int,
    sequence: int,
    cargo: bytes,
    *,
    continuation: bool = False,
    remaining_cargo_length: Optional[int] = None,
) -> bytes:
    """Build one SHTP transfer.

    ``remaining_cargo_length`` is useful for constructing fragmented transfers:
    it is the amount of cargo remaining *before* the supplied chunk is consumed.
    """

    if not 0 <= channel <= 0xFF:
        raise ValueError("channel must fit in uint8")
    if not 0 <= sequence <= 0xFF:
        raise ValueError("sequence must fit in uint8")

    remaining = len(cargo) if remaining_cargo_length is None else remaining_cargo_length
    if remaining < len(cargo):
        raise LengthError("transfer chunk is larger than the declared remaining cargo")

    length = remaining + HEADER_SIZE
    if length > MAX_ENCODED_LENGTH:
        raise LengthError(f"SHTP length exceeds protocol maximum: {length}")

    encoded_length = length | (0x8000 if continuation else 0)
    return bytes(
        (encoded_length & 0xFF, (encoded_length >> 8) & 0xFF, channel, sequence)
    ) + bytes(cargo)


@dataclass
class _PendingCargo:
    channel: int
    first_sequence: int
    last_sequence: int
    total_length: int
    data: bytearray
    last_activity: float


class SHTPReassembler:
    """Validate receive sequences and reassemble one fragmented cargo.

    SHTP continuations are contiguous. If a different channel arrives before a
    pending cargo is complete, the incomplete cargo is discarded and an error
    is reported. Sequence checking remains independent for every channel.
    """

    def __init__(self, timeout_seconds: float = 0.250) -> None:
        if timeout_seconds <= 0:
            raise ValueError("timeout_seconds must be positive")
        self.timeout_seconds = timeout_seconds
        self._next_sequence: Dict[int, int] = {}
        self._pending: Optional[_PendingCargo] = None

    @property
    def has_pending_cargo(self) -> bool:
        return self._pending is not None

    def reset(self, *, clear_sequences: bool = False) -> None:
        """Discard incomplete cargo and optionally forget channel sequences."""

        self._pending = None
        if clear_sequences:
            self._next_sequence.clear()

    def expire(self, now: float) -> bool:
        """Discard timed-out partial cargo and return whether one expired."""

        if self._pending is None:
            return False
        if now - self._pending.last_activity < self.timeout_seconds:
            return False
        self._pending = None
        return True

    def _accept_sequence(self, channel: int, sequence: int) -> None:
        expected = self._next_sequence.get(channel)
        self._next_sequence[channel] = (sequence + 1) & 0xFF
        if expected is not None and sequence != expected:
            self._pending = None
            raise SequenceError(
                f"channel {channel} expected sequence {expected}, got {sequence}"
            )

    def feed_transfer(self, transfer: bytes, *, now: float) -> Optional[SHTPMessage]:
        """Consume one physical transfer and return a message when complete."""

        header = parse_shtp_header(transfer)
        chunk = transfer[HEADER_SIZE:]
        declared_remaining = header.remaining_cargo_length

        if len(chunk) > declared_remaining:
            self._pending = None
            raise LengthError(
                f"transfer contains {len(chunk)} cargo bytes, declared {declared_remaining}"
            )

        if self._pending is not None and self.expire(now):
            raise ReassemblyError("partial SHTP cargo timed out")

        if self._pending is not None and header.channel != self._pending.channel:
            old_channel = self._pending.channel
            self._pending = None
            raise ReassemblyError(
                f"channel changed from {old_channel} to {header.channel} during continuation"
            )

        self._accept_sequence(header.channel, header.sequence)

        if self._pending is None:
            if header.continuation:
                raise ReassemblyError("continuation received without an initial transfer")

            if len(chunk) == declared_remaining:
                return SHTPMessage(
                    channel=header.channel,
                    first_sequence=header.sequence,
                    last_sequence=header.sequence,
                    cargo=bytes(chunk),
                )

            self._pending = _PendingCargo(
                channel=header.channel,
                first_sequence=header.sequence,
                last_sequence=header.sequence,
                total_length=declared_remaining,
                data=bytearray(chunk),
                last_activity=now,
            )
            return None

        pending = self._pending
        expected_remaining = pending.total_length - len(pending.data)
        if not header.continuation:
            self._pending = None
            raise ReassemblyError("continuation flag was cleared before cargo completed")
        if declared_remaining != expected_remaining:
            self._pending = None
            raise LengthError(
                f"continuation declares {declared_remaining} remaining bytes, "
                f"expected {expected_remaining}"
            )

        pending.data.extend(chunk)
        pending.last_sequence = header.sequence
        pending.last_activity = now
        if len(chunk) < declared_remaining:
            return None

        message = SHTPMessage(
            channel=pending.channel,
            first_sequence=pending.first_sequence,
            last_sequence=pending.last_sequence,
            cargo=bytes(pending.data),
        )
        self._pending = None
        return message
