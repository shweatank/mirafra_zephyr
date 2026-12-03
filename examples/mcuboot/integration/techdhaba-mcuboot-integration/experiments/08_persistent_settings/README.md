# Keep NVS configuration through upgrade and rollback

Run commands from repository root. See root README for signing, provisioning and transport prerequisites.


Build both versions with `--feature settings`. Check storage_partition is present, does not overlap slots/scratch, and is large enough for two NVS sectors. Provision App1 once. In the serial shell:

```text
cfg 75
cfg
lab reset
cfg
```

Expect `interval=75` after reset. Upload settings-enabled App2 using MCUmgr, mark Test, reset, and run `cfg` again. It must still be 75. First reset without confirmation to verify App1 also reads 75. Repeat upgrade and confirm to verify persistence after acceptance.

Implementation in `firmware/src/persistent.c`: explicit four-byte little-endian setting td/interval, stable range checks, RAM change only after successful save. No auto-incrementing boot counter creates writes on every boot. Default=30 only when no saved value exists.

Acceptance: the chosen value survives both image directions. Do not mass erase when testing. MCUboot swaps images, not settings records: destructive schema migration can break rollback even when image restore succeeds.

## Evidence

Copy docs/EVIDENCE_TEMPLATE.md to an untracked evidence/ file; record actual observations.
