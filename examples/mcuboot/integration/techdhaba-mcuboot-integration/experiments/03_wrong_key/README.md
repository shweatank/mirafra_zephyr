# Reject firmware signed by a different key

Run commands from repository root. See root README for signing, provisioning and transport prerequisites.


Keep the baseline MCUboot trusted key A unchanged. Generate key B and re-sign a normal unencrypted single-image App2 payload:

```bash
python3 "$ZEPHYR_BASE/../bootloader/mcuboot/scripts/imgtool.py" keygen -k keys/lab-B.pem -t ecdsa-p256
python3 tools/resign.py build-app2/firmware/zephyr/zephyr.signed.bin artifacts/app2-keyB.bin --imgtool "$ZEPHYR_BASE/../bootloader/mcuboot/scripts/imgtool.py" --key keys/lab-B.pem --slot-size ACTUAL_SLOT_SIZE
python3 tools/labctl.py upload artifacts/app2-keyB.bin
python3 tools/labctl.py list
```

Use the actual slot size from generated DTS as decimal or 0x hex. Request a test only if management accepts the upload. Validation can reject at upload/test time or boot time depending on configuration. Never flash the MCUboot built with B: that would change the trust root and invalidate the experiment. Re-sign tool preserves payload/version, regenerates TLVs, and deliberately does not retain old multi-image dependencies.

Acceptance: App2 signed with B never executes; App1 remains recoverable. A successful transfer is not signature acceptance. Keep only public fingerprints in evidence.

## Evidence

Copy docs/EVIDENCE_TEMPLATE.md to an untracked evidence/ file; record actual observations.
