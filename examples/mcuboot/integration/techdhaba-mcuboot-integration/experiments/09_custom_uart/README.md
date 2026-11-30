# Custom UART downloader with length, offset and readback checks

Run commands from repository root. See root README for signing, provisioning and transport prerequisites.


This lab deliberately implements a simple application-level hex chunk protocol over the Zephyr shell. It is slower than SMP and supports restart-from-zero, not persistent resume. It is restricted to reference nRF52840 DK uniform MOVE-swap layout. No HTTP transport is claimed.

```bash
python3 tools/build.py --variant app1 --feature custom --key keys/lab-A.pem --out build-custom1
python3 tools/build.py --variant app2 --feature custom --key keys/lab-A.pem --out build-custom2
west flash -d build-custom1
python3 -m pip install -r requirements-host.txt
python3 tools/custom_upload.py --port /dev/ttyACM0 build-custom2/firmware/zephyr/zephyr.signed.bin
```

Close other terminal applications. The host sends begin SIZE SHA256, contiguous data OFFSET HEX, then finish. Firmware rejects an active/pending trial, bounds size conservatively with trailer/spare-sector margin, erases only secondary, writes through flash_img, flushes final block, reads flash SHA256, and requests TEST only after exact length and integrity match. MCUmgr image group is disabled in this variant, avoiding a second writer. Use `lab reset`, inspect App2, then `lab confirm`. A received SHA256 is transport integrity only; MCUboot still authenticates the signed image.

Fault cases:

```bash
python3 tools/custom_upload.py --port /dev/ttyACM0 build-custom2/firmware/zephyr/zephyr.signed.bin --stop-after 1024
```

No finish is sent, so no pending request is created. Reset to drop the volatile transfer state. Manually try `dfu data 999 0011` during an upload to verify offset rejection, `dfu finish` too early to verify length rejection, and `dfu abort` to release the writer. Rejected malformed chunks leave the session active so the correct contiguous chunk can be retried; flash errors discard it. No active-session timeout is implemented: abort or reset after a disconnected host. The shell is a single serialized writer context.

Acceptance: only a complete readback-matching image becomes pending. Slot1 old backup is deliberately erased when beginning a new update from a confirmed baseline. The default app2 must not be configured to auto-request another update on startup.

## Evidence

Copy docs/EVIDENCE_TEMPLATE.md to an untracked evidence/ file; record actual observations.
