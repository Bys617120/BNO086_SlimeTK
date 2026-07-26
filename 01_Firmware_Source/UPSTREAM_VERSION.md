# Upstream Firmware Baseline

Purpose: identifies the exact official SlimeVR firmware revision used as the starting point for BNO086 development.

| Field | Value |
|---|---|
| Repository | `SlimeVR/SlimeVR-Tracker-ESP` |
| Source URL | https://github.com/SlimeVR/SlimeVR-Tracker-ESP |
| Upstream branch | `main` |
| Locked commit | `5e680f7cb0912a2de28574fba3530c4bcd99a959` |
| Commit date | `2026-06-09T03:10:52+03:00` |
| Commit title | `Performance measurement (#532)` |
| Retrieved on | `2026-07-27` |
| Local source folder | `SlimeVR-Tracker-ESP-Upstream/` |
| Clone type | Shallow clone (`--depth 1`) |

## Baseline Policy

- The upstream folder is kept unmodified as a reference copy.
- HEAD is detached at the locked commit so the baseline does not move with the remote `main` branch.
- BNO086 implementation changes must be made in a separate development copy or branch created in a later step.
- Any future baseline update must record the old and new commit IDs and the reason for updating.

## Initial Compatibility Statement

The upstream README explicitly lists `BNO085 & BNO086 (IMU_BNO085)` as supported. The historical configuration name must not be treated as permission to replace the project BNO086 with BNO085.
