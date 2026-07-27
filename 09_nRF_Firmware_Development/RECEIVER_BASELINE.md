# Receiver Baseline Build

Build date: 2026-07-27
Result: PASS with one explicit upstream compatibility override

## Reproducible inputs

- Application: SlimeVR/SlimeVR-Tracker-nRF-Receiver
- Application commit: `e3d66d5dbf70db47fe0e854fb0b00599bf2c20b3`
- Local development branch: `receiver-baseline`
- Nordic toolchain: NCS v3.3.0 bundle `0c0f19d91c`
- NCS manifest branch: `v3.3.0-preview3-branch`
- NCS manifest commit: `b5f643e153d95c909d2f54c98a39f5697101c5e8`
- Frozen active manifest: `Manifests/RECEIVER_NCS_V3.3.0_PREVIEW3_ACTIVE.yml`
- Board target: `nrf52840dongle/nrf52840`

## Baseline compatibility finding

The unmodified command failed at link time because the selected preview SDK
enabled both the legacy USB device stack and the next-generation USB device
stack. Both stacks emitted the same CDC ACM devicetree device symbol:

```text
multiple definition of `__device_dts_ord_117'
```

The Receiver application is written against the legacy HID and USB APIs. The
successful baseline therefore explicitly disables the new stack without
changing upstream source files:

```text
-DCONFIG_USB_DEVICE_STACK_NEXT=n
```

This override should remain in the Receiver build helper until the upstream
application migrates to the new Zephyr USB device stack or its SDK defaults no
longer enable both implementations.

## Successful build command

```bash
nrfutil toolchain-manager launch --ncs-version v3.3.0 \
  --chdir 09_nRF_Firmware_Development/SDK_Workspaces/receiver-ncs -- \
  west build \
  --board nrf52840dongle/nrf52840 \
  --pristine=always \
  /absolute/path/to/09_nRF_Firmware_Development/Receiver_Workspace \
  --build-dir /absolute/path/to/09_nRF_Firmware_Development/Receiver_Workspace/build \
  -- \
  -DNCS_TOOLCHAIN_VERSION=NONE \
  -DBOARD_ROOT=/absolute/path/to/09_nRF_Firmware_Development/Receiver_Workspace \
  -DCONFIG_USB_DEVICE_STACK_NEXT=n
```

## Memory use

| Region | Used | Available | Use |
| --- | ---: | ---: | ---: |
| Flash | 106,836 B | 868 KiB | 12.02% |
| RAM | 39,552 B | 256 KiB | 15.09% |

## Generated artifacts

Generated binaries are kept locally under `Artifacts/Receiver_Baseline/` and
are intentionally ignored by Git.

| Artifact | Size | SHA-256 |
| --- | ---: | --- |
| `SlimeNRF_nRF52840_Dongle_Receiver.hex` | 300,443 B | `a3c1198b74375bef0d2c8b2b4fdccbfdcc04f7304e0547d49f9ce0aa6f720bbf` |
| `SlimeNRF_nRF52840_Dongle_Receiver.elf` | 4,422,080 B | `1d4db3c7c86506f9c8362ec9e1f9d330fd3f55609fb76f38de526a2d7ed085d2` |
| `SlimeNRF_nRF52840_Dongle_Receiver_merged.hex` | 293,658 B | `4250a2c3cc51045d58e245edb33c1cba5b8aed9f4d62b8b4f46f1eec746fa6bc` |

## Recorded upstream warnings

- The Receiver still uses deprecated legacy Zephyr USB/HID APIs.
- `timer.c` passes a const timer instance to newer nrfx functions that expect a
  mutable pointer.
- `tdma_window_allocations` initializes an 8-bit value with 256 and therefore
  wraps to zero; the upstream comment states it is unused.

These warnings do not block the baseline, but they are technical debt to
resolve separately from the BNO086 Tracker driver.
