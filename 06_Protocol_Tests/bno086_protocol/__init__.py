"""Host-side BNO086 SHTP/SH-2 protocol helpers."""

from .sh2 import (
    ARVR_STABILIZED_GAME_ROTATION_VECTOR,
    ProductID,
    QuaternionReport,
    ReportError,
    build_product_id_request,
    build_set_feature_command,
    parse_arvr_game_rotation_vector,
    parse_product_id_response,
)
from .shtp import (
    LengthError,
    ProtocolError,
    ReassemblyError,
    SequenceError,
    SHTPHeader,
    SHTPMessage,
    SHTPReassembler,
    build_shtp_packet,
    parse_shtp_header,
)

__all__ = [
    "ARVR_STABILIZED_GAME_ROTATION_VECTOR",
    "LengthError",
    "ProductID",
    "ProtocolError",
    "QuaternionReport",
    "ReassemblyError",
    "ReportError",
    "SHTPHeader",
    "SHTPMessage",
    "SHTPReassembler",
    "SequenceError",
    "build_product_id_request",
    "build_set_feature_command",
    "build_shtp_packet",
    "parse_arvr_game_rotation_vector",
    "parse_product_id_response",
    "parse_shtp_header",
]
