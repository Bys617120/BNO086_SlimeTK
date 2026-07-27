# SlimeNRF License Audit

Audit date: 2026-07-27

Both official repositories include `LICENSE-MIT` and `LICENSE-APACHE` and state
that their code is available under either MIT or Apache License 2.0, unless a
file says otherwise.

Project policy:

- Keep locked upstream repositories as Git submodules so provenance and
  upstream license files remain intact.
- Retain copyright, license, attribution, and file-specific notices.
- Mark modified upstream-derived files clearly when Apache-2.0 obligations
  apply.
- Audit all NCS/Zephyr modules separately before distributing combined binary
  images; the top-level SlimeNRF license does not replace dependency licenses.
- Do not publish Nordic proprietary packages, credentials, signing keys, or
  locally installed SDK/toolchain files in this repository.

No BNO086 driver has been copied from a third-party project at this stage. The
host protocol tests are original project code under the repository MIT License.
