# Locked SlimeNRF Upstream Versions

Lock date: 2026-07-27

## Tracker firmware

- Repository: https://github.com/SlimeVR/SlimeVR-Tracker-nRF
- Default branch: `main`
- Locked commit: `aa93e5c815b0c236121edc39946bd43afb35bbe7`
- Commit date: `2026-05-29T10:23:04-05:00`
- Commit title: `Add sensor rotation to Kconfig`
- Local submodule: `SlimeVR-Tracker-nRF-Upstream/`
- Upstream license: dual MIT or Apache-2.0
- `west.yml` NCS revision: `v3.1-branch`
- NCS branch head observed at lock time:
  `0ffb46b8b9ae31bfd313a49789844406f4fb1fdb`

## Receiver firmware

- Repository: https://github.com/SlimeVR/SlimeVR-Tracker-nRF-Receiver
- Default branch: `main`
- Locked commit: `e3d66d5dbf70db47fe0e854fb0b00599bf2c20b3`
- Commit date: `2026-04-04T14:56:18-05:00`
- Commit title: `Merge branch 'dev'`
- Local submodule: `SlimeVR-Tracker-nRF-Receiver-Upstream/`
- Upstream license: dual MIT or Apache-2.0
- `west.yml` NCS revision: `v3.3.0-preview3-branch`
- NCS branch head observed at lock time:
  `b5f643e153d95c909d2f54c98a39f5697101c5e8`

## Reproducibility warning

Both manifests refer to moving branch names rather than immutable NCS commit
IDs, and the Tracker and Receiver use different NCS branches. Merely cloning
these repositories does not freeze all transitive Zephyr dependencies.

The baseline setup must initialize each workspace separately and save the
resolved output of `west manifest --freeze`. Development and CI should then use
the generated lock records rather than assuming the branch heads remain stable.

The official Smol documentation currently demonstrates NCS/toolchain `v3.1.1`.
That documentation matches the Tracker's 3.1 family but not the Receiver's
`v3.3.0-preview3-branch`; the two official firmware projects must therefore be
built and recorded as separate environments until compatibility is proven.
