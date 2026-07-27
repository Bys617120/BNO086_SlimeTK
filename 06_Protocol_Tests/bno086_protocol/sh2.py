"""SH-2 control and orientation report helpers used by the tracker."""

from dataclasses import dataclass
import math
import struct
from typing import Tuple

from .shtp import ProtocolError


PRODUCT_ID_RESPONSE = 0xF8
PRODUCT_ID_REQUEST = 0xF9
SET_FEATURE_COMMAND = 0xFD
ARVR_STABILIZED_GAME_ROTATION_VECTOR = 0x29


class ReportError(ProtocolError):
    """Raised when an SH-2 report is malformed or unexpected."""


@dataclass(frozen=True)
class ProductID:
    reset_cause: int
    software_major: int
    software_minor: int
    software_part_number: int
    software_build_number: int
    software_patch: int
    reserved: bytes


@dataclass(frozen=True)
class QuaternionReport:
    sequence: int
    status: int
    delay: int
    raw_i: int
    raw_j: int
    raw_k: int
    raw_real: int
    i: float
    j: float
    k: float
    real: float
    source_norm: float

    @property
    def normalized(self) -> Tuple[float, float, float, float]:
        """Return unit quaternion in SH-2 component order: i, j, k, real."""

        return (
            self.i / self.source_norm,
            self.j / self.source_norm,
            self.k / self.source_norm,
            self.real / self.source_norm,
        )


def build_product_id_request() -> bytes:
    return bytes((PRODUCT_ID_REQUEST, 0x00))


def parse_product_id_response(report: bytes) -> ProductID:
    if len(report) != 16:
        raise ReportError(f"Product ID Response must be 16 bytes, got {len(report)}")
    if report[0] != PRODUCT_ID_RESPONSE:
        raise ReportError(f"expected Product ID Response 0xF8, got 0x{report[0]:02X}")

    return ProductID(
        reset_cause=report[1],
        software_major=report[2],
        software_minor=report[3],
        software_part_number=int.from_bytes(report[4:8], "little"),
        software_build_number=int.from_bytes(report[8:12], "little"),
        software_patch=int.from_bytes(report[12:14], "little"),
        reserved=bytes(report[14:16]),
    )


def build_set_feature_command(
    feature_report_id: int,
    report_interval_us: int,
    *,
    feature_flags: int = 0,
    change_sensitivity: int = 0,
    batch_interval_us: int = 0,
    sensor_specific_configuration: int = 0,
) -> bytes:
    """Encode the 17-byte SH-2 Set Feature Command."""

    for name, value, maximum in (
        ("feature_report_id", feature_report_id, 0xFF),
        ("feature_flags", feature_flags, 0xFF),
        ("change_sensitivity", change_sensitivity, 0xFFFF),
        ("report_interval_us", report_interval_us, 0xFFFFFFFF),
        ("batch_interval_us", batch_interval_us, 0xFFFFFFFF),
        (
            "sensor_specific_configuration",
            sensor_specific_configuration,
            0xFFFFFFFF,
        ),
    ):
        if not 0 <= value <= maximum:
            raise ValueError(f"{name} must be between 0 and {maximum}")

    return struct.pack(
        "<BBB H III",
        SET_FEATURE_COMMAND,
        feature_report_id,
        feature_flags,
        change_sensitivity,
        report_interval_us,
        batch_interval_us,
        sensor_specific_configuration,
    )


def parse_arvr_game_rotation_vector(report: bytes) -> QuaternionReport:
    """Decode report 0x29 and expose both Q14 and normalized components."""

    if len(report) != 12:
        raise ReportError(f"rotation vector report must be 12 bytes, got {len(report)}")
    if report[0] != ARVR_STABILIZED_GAME_ROTATION_VECTOR:
        raise ReportError(
            "expected ARVR-Stabilized Game Rotation Vector "
            f"0x29, got 0x{report[0]:02X}"
        )

    raw_i, raw_j, raw_k, raw_real = struct.unpack_from("<hhhh", report, 4)
    scale = 1 << 14
    i, j, k, real = (value / scale for value in (raw_i, raw_j, raw_k, raw_real))
    norm = math.sqrt(i * i + j * j + k * k + real * real)
    if norm == 0.0:
        raise ReportError("all-zero quaternion is invalid")

    return QuaternionReport(
        sequence=report[1],
        status=report[2],
        delay=report[3],
        raw_i=raw_i,
        raw_j=raw_j,
        raw_k=raw_k,
        raw_real=raw_real,
        i=i,
        j=j,
        k=k,
        real=real,
        source_norm=norm,
    )
