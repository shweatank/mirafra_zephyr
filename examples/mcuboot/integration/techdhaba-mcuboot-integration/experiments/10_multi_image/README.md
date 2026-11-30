# Coordinate two image pairs with signed dependencies

Run commands from repository root. See root README for signing, provisioning and transport prerequisites.


A single-image nRF52840 DK cannot run this as a two-component platform by adding one Kconfig line. This folder supplies integration source for an EXISTING two-image platform; bootloader partitions, image execution ownership, inter-core health reporting and recovery transaction are platform responsibilities. No hardware two-image result is claimed.

Files:

- `multi_image/coordinator.c`: preflight guard, per-image TEST requests, explicit partial-state results, health-gated confirmation. Add it to the component allowed to control both images and configure CONFIG_UPDATEABLE_IMAGE_NUMBER >= 2 plus MCUboot's matching image count and slots.
- `multi_image/sign_pair.py`: real imgtool invocations for reciprocal minimum-version dependencies. Use raw linked payload binaries without existing MCUboot headers, the correct per-image slot size, a configured key and header size.

```bash
python3 multi_image/sign_pair.py --imgtool "$ZEPHYR_BASE/../bootloader/mcuboot/scripts/imgtool.py" --key keys/lab-A.pem --raw0 /absolute/path/component0.raw.bin --raw1 /absolute/path/component1.raw.bin --slot0-size 0xACTUAL --slot1-size 0xACTUAL --out artifacts/pair
```

Replace the symbolic sizes with actual values from that platform. Both v2 images require the other image >=2.0.0. Upload each to its own inactive slot with a client/server that supports multi-image targeting. Do not run two ordinary single-image uploads and assume one goes to pair 1. Assert both candidates are complete and compatible, call td_stage_pair, and reset only after platform reconciliation succeeds. Call td_accept_pair only when both components report health.

Fault experiment: stage pair0 v2 but leave pair1 v1; MCUboot dependency handling should prevent an incompatible accepted set. Inject failure between the two pending writes and between confirmations. Coordinator returns -EINPROGRESS on partial writes and intentionally DOES NOT reboot, erase, or pretend to undo metadata. A later unexpected power loss can still reset that state; signed dependencies and platform recovery must cope with it. Reciprocal minimum dependencies do not guarantee atomic flashing or exact version equality.

Acceptance requires actual hardware evidence for valid pair boot, incompatible pair rejection, coordinated revert, partial-request recovery, and partial-confirmation recovery. Until those platform pieces exist this experiment remains a guarded integration module, not a complete deployable two-image system.

## Evidence

Copy docs/EVIDENCE_TEMPLATE.md to an untracked evidence/ file; record actual observations.
