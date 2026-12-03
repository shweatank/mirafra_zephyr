# BLE SMP firmware update

Run commands from repository root. See root README for signing, provisioning and transport prerequisites.


Build both images with `--feature ble`; initial provisioning uses build-ble1. On a BLE-capable host use an SMP-compatible client (for example Nordic Device Manager for the management protocol) and find **TechDhaba-DFU**. Select the signed application from build-ble2, upload it to the inactive image, mark it Test, reset, reconnect and confirm after checks. Do not choose an upload-and-confirm/permanent option for the revert exercise.

Firmware implementation: `firmware/src/main.c` initializes Bluetooth and advertises the SMP service UUID. `profiles/ble.conf` enables the MCUmgr Bluetooth transport. Default serial-shell transport remains available for evidence and recovery. BLE service registration comes from Zephyr's MCUmgr transport.

Acceptance: the same trial/confirm/revert results as serial, independent of transport. If the device is not discovered, inspect BT initialization and advertising return codes, then radio support. No NXP radio support is assumed. This lab intentionally does not enable pairing/authentication; add access control before any deployment. BLE client-specific connection syntax is not represented as a fake universal CLI command.

## Evidence

Copy docs/EVIDENCE_TEMPLATE.md to an untracked evidence/ file; record actual observations.
