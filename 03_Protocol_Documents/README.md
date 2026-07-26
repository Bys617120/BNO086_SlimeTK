# BNO086 Protocol Documents

Purpose: index the protocol and product documents required to validate and develop the BNO086 SlimeVR tracker firmware.

The project directory is named `BNO086_SlimeTK`, matching the mandatory target device. BNO085 information is reference material only.

## Local research contents

- `PDF/`: frozen source documents retained locally and excluded from the public Git repository.
- `Extracted_Text/`: searchable text extracted for local research and excluded from the public Git repository.
- `Checksums/SHA256SUMS.txt`: integrity hashes for the frozen PDFs.
- `SOURCE_INDEX.md`: source authority, revision, provenance, and intended use.
- `PROTOCOL_USAGE.md`: protocol-to-driver mapping for the current SlimeVR baseline.

## Validation status

All five downloads were checked as real PDF documents with `file` and Poppler metadata tools. Their first pages were rendered and visually inspected. Page counts and document identities agree with the source index.

The standalone Sensor Hub Transport Protocol document is an original CEVA/Hillcrest publication preserved by SparkFun's BNO086 documentation site. It is classified as a trusted mirror because a current CEVA direct-download URL was not identified during this research step.

## Maintenance rule

Do not silently replace a PDF. When a newer revision is found, retain the old revision, add the new file with a revision suffix, update `SOURCE_INDEX.md`, and regenerate the checksum manifest.

## Public repository policy

The public repository contains source URLs, revisions, checksums, and project-written implementation notes. It does not redistribute CEVA/Hillcrest PDFs or their extracted full text. Users should obtain the documents from the sources listed in `SOURCE_INDEX.md`.
