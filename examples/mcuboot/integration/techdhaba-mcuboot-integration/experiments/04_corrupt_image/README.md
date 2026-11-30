# Reject corrupted image content

Run commands from repository root. See root README for signing, provisioning and transport prerequisites.


```bash
python3 tools/labctl.py corrupt build-app2/firmware/zephyr/zephyr.signed.bin artifacts/app2-corrupt.bin
python3 tools/labctl.py upload artifacts/app2-corrupt.bin
python3 tools/labctl.py list
```

The parser locates payload using the image header and flips exactly one payload bit, leaving original file and header unchanged. It rejects unsupported flags and out-of-bounds headers. If image management rejects the corrupted image, record that outcome; do not bypass verification to force a test. Otherwise request test and reset using the reported candidate hash and inspect MCUboot logs.

Acceptance: corrupted App2 never executes; confirmed App1 boots or remains active. Remove corrupted image through your release's supported image-management operation or overwrite it with a new complete transfer; do not write trailers by hand.

## Evidence

Copy docs/EVIDENCE_TEMPLATE.md to an untracked evidence/ file; record actual observations.
