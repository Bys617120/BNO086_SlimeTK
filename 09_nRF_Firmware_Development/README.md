# nRF Firmware Development

Purpose: maintain local editable SlimeNRF applications, isolated Nordic SDK
workspaces, reproducible build scripts, and baseline results without modifying
the locked upstream submodules in `08_nRF_Firmware_Source/`.

## Local ignored workspaces

- `Tracker_Workspace/`: editable Tracker checkout pinned to the locked upstream
  commit.
- `Receiver_Workspace/`: editable Receiver checkout pinned to the locked
  upstream commit.
- `SDK_Workspaces/`: large `west` workspaces and Nordic/Zephyr dependencies.
- `Artifacts/`: generated HEX, UF2, ELF, map, logs, and checksums.

These directories are ignored because they contain generated files, large
third-party dependency trees, and local machine paths.

## Tracked records

- `TOOLCHAIN.md`: installed host tools and exact Nordic toolchain bundles.
- `TRACKER_BASELINE.md`: reproducible unmodified Tracker build result.
- `RECEIVER_BASELINE.md`: Receiver build result and required USB compatibility
  override.
- `Manifests/`: frozen active west manifests for exact dependency revisions.
- Future build helpers belong here.

Never store signing keys, pairing secrets, device identifiers, or proprietary
Nordic installation packages in the repository.
