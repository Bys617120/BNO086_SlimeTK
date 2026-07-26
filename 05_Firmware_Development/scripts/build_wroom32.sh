#!/bin/sh
set -eu

script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
project_dir=$(CDPATH= cd -- "$script_dir/../.." && pwd)
firmware_dir="$project_dir/05_Firmware_Development/SlimeVR-Tracker-ESP-BNO086"
python_shim_dir="/usr/local/opt/python@3.14/libexec/bin"

if ! command -v pio >/dev/null 2>&1; then
	echo "PlatformIO Core is required. Install it with: brew install platformio" >&2
	exit 1
fi

if [ ! -x "$python_shim_dir/python" ]; then
	echo "Homebrew Python shim not found at $python_shim_dir/python" >&2
	exit 1
fi

if [ ! -d "$firmware_dir/.git" ]; then
	echo "Editable firmware checkout is missing: $firmware_dir" >&2
	exit 1
fi

cd "$firmware_dir"
PATH="$python_shim_dir:$PATH" exec pio run -e BOARD_WROOM32
