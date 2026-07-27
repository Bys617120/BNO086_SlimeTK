# SlimeNRF Firmware Sources

Purpose: preserve immutable, reviewable upstream baselines for the final
nRF52840 tracker and its required USB receiver.

The two upstream repositories are represented as Git submodules. Do not develop
inside these locked directories. Future BNO086 changes belong in separate local
editable checkouts under `09_nRF_Firmware_Development/`.

## Locked repositories

- `SlimeVR-Tracker-nRF-Upstream/`: official nRF52/nRF54L tracker firmware.
- `SlimeVR-Tracker-nRF-Receiver-Upstream/`: official nRF receiver/dongle
  firmware.

Exact revisions, dates, manifest branches, and license notes are recorded in
`UPSTREAM_VERSIONS.md`.

Clone this project with:

```bash
git clone --recurse-submodules https://github.com/Bys617120/BNO086_SlimeTK.git
```

For an existing clone:

```bash
git submodule update --init --recursive
```
