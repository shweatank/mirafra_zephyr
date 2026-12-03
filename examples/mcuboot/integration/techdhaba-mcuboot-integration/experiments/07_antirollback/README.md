# Version-based anti-rollback in a separate overwrite build

Run commands from repository root. See root README for signing, provisioning and transport prerequisites.


This is an independently provisioned experiment. OVERWRITE mode cannot provide the trial-and-revert behavior of experiments 01–06. Do not switch an already deployed bootloader mode casually.

```bash
python3 tools/build.py --variant app1 --key keys/lab-A.pem --antirollback --out build-ar1
python3 tools/build.py --variant app2 --key keys/lab-A.pem --antirollback --out build-ar2
west flash -d build-ar1
```

Inspect MCUboot .config: overwrite-only and MCUBOOT_DOWNGRADE_PREVENTION must both be enabled. Inspect application .config for MCUBOOT_BOOTLOADER_NO_DOWNGRADE. Upload signed v2 from build-ar2 using labctl, then request a permanent upgrade:

```bash
python3 tools/labctl.py upload build-ar2/firmware/zephyr/zephyr.signed.bin
python3 tools/labctl.py list
python3 tools/labctl.py activate ACTUAL_V2_HASH --permanent
```

Now upload the signed v1 application from build-ar1, keeping the bootloader unchanged. Attempt permanent activation. Management or MCUboot should reject the downgrade; record where rejection occurs. Do not force a reset after a failed pending request.

Acceptance: installed v2 continues running; trusted-key v1 cannot replace it through the updater. This is software version policy, not hardware-monotonic tamper-proof storage. The re-signing tool accepts --security-counter to create protected TLVs, but NO trusted hardware counter backend is implemented here. Signing a counter alone does not enforce it. MCUboot's resolved version and mode restrictions remain authoritative.

## Evidence

Copy docs/EVIDENCE_TEMPLATE.md to an untracked evidence/ file; record actual observations.
