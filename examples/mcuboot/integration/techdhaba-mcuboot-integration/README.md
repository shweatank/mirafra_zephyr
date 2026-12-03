# TechDhaba Zephyr + MCUboot integration experiments

Ten integration experiments, shared firmware, commented C, host tools, and the ten earlier basic projects in `basics/`. Target: **Zephyr v4.2.0**, SDK 0.17.x, reference **nrf52840dk/nrf52840**. The Nordic reference supplies on-board BLE and uniform internal flash; it does not imply an NXP board has either. Serial experiments can be ported to an NXP board with compatible partitions. No board model was supplied for NXP.

## Status

The host test suite and Git/archive integrity checks have been run. **Firmware is not compiled or hardware-tested in this environment** because no Zephyr checkout, CMake, west, SDK or target board is installed. The repository includes actual source/configuration and build commands, but is a teaching implementation, not a validated production updater. Each experiment specifies observable acceptance criteria; no claimed success log is fabricated.

## Experiments

| Folder | What is implemented | Hardware dependency |
|---|---|---|
| 01_serial | SMP over serial-shell transport, manual test/confirm/reset | UART + MCUboot slots |
| 02_ble | BLE advertising + SMP service, shared boot logic | BLE-capable board/controller |
| 03_wrong_key | Re-sign with key B while bootloader trusts A | Initial provisioning with A |
| 04_corrupt_image | Bounds-checked payload bit flip | Signed unencrypted image |
| 05_interrupted_upload | Timed host-process cancellation and safe restart | Serial/BLE SMP |
| 06_power_loss | Armed relay orchestration with power restore in finally | User-controlled relay |
| 07_antirollback | Separate overwrite-only version downgrade policy | Separate bootloader provisioning |
| 08_persistent_settings | NVS-backed version-stable configuration | storage_partition |
| 09_custom_uart | Chunk protocol, length/offset checks, SHA256 readback, TEST request | Reference MOVE-swap geometry |
| 10_multi_image | Two-image coordinator module + reciprocal dependency signing | Existing two-image platform; not stand-alone |

Read each `experiments/*/README.md`. Configuration and CLI help explain their boundaries.

## Quick start

Use an existing initialized v4.2.0 Zephyr workspace, or initialize one with `west init -m https://github.com/zephyrproject-rtos/zephyr --mr v4.2.0 zephyr-workspace`, then `west update` and `west zephyr-export`. Install the release's Python requirements, host build dependencies, and ARM Zephyr SDK as described in the official getting-started guide. This repository is an application repository, not a new west manifest and does not vendor Zephyr.

```bash
# Run from this repository. Set a real absolute path before these commands.
export ZEPHYR_BASE=/absolute/path/to/zephyr-workspace/zephyr
source "$ZEPHYR_BASE/zephyr-env.sh"
mkdir -p keys artifacts evidence
# Generate a disposable lab signing key; key directory is gitignored.
python3 "$ZEPHYR_BASE/../bootloader/mcuboot/scripts/imgtool.py" keygen -k keys/lab-A.pem -t ecdsa-p256
python3 tools/build.py --variant app1 --key keys/lab-A.pem --out build-app1
python3 tools/build.py --variant app2 --key keys/lab-A.pem --out build-app2
# INITIAL provisioning only: flashes bootloader and baseline.
west flash -d build-app1
# Find the signed APPLICATION image, not merged output or MCUboot.
find build-app2 -name zephyr.signed.bin
```

Inspect generated partition maps and verify they match between builds before flashing. The firmware uses board-provided slot0/slot1 partitions; there are no invented flash addresses. MOVE swap needs spare-sector capacity; sysbuild propagates mode to the application. Retained old firmware in secondary is deliberately replaced on the next upload. Never mass-erase a provisioned device to demonstrate OTA.

### Configure the host serial client

Install the Go `mcumgr` CLI from Apache Mynewt (see docs/SOURCES.md). A connection named `dev` is assumed in examples. For the Go CLI:

```bash
mcumgr conn add dev type=serial connstring='dev=/dev/ttyACM0,baud=115200'
python3 tools/labctl.py --connection dev upload build-app2/firmware/zephyr/zephyr.signed.bin
python3 tools/labctl.py --connection dev list
# Copy the actual App2 hash from image list into the next command.
python3 tools/labctl.py --connection dev activate APP2_HASH_FROM_LIST
```

The sysbuild application-domain path normally uses `firmware`; trust the path actually printed by build.py. Close terminals before a host client opens the same UART. Default firmware is **SMP over shell**, not the separate `MCUMGR_TRANSPORT_UART`; enabling both on the same UART can conflict.

App1 auto-confirms only after its enabled startup checks succeed. App2 deliberately stays unconfirmed. Verify its banner/settings, then run `lab confirm` on the serial shell or `python3 tools/labctl.py confirm` from the host. Reset an unconfirmed App2 to restore App1. A hung App2 needs an independently configured watchdog or a hardware reset; there is no automatic MCUboot trial timer here. Startup errors leave the shell alive but do not auto-reset.

## Firmware variants

```bash
# Include the same feature on BOTH app versions for an end-to-end update test.
python3 tools/build.py --variant app1 --feature ble --key keys/lab-A.pem --out build-ble1
python3 tools/build.py --variant app2 --feature ble --key keys/lab-A.pem --out build-ble2
python3 tools/build.py --variant app1 --feature settings --key keys/lab-A.pem --out build-settings1
python3 tools/build.py --variant app2 --feature settings --key keys/lab-A.pem --out build-settings2
python3 tools/build.py --variant app2 --feature fail --key keys/lab-A.pem --out build-fail2
```

`--feature` may be repeated. Use separate build directories when changing features. Lab BLE and local shell management are unauthenticated; use an isolated lab device. A signature authenticates an image and does not authorize arbitrary management commands.

## Host verification

```bash
python3 -m unittest discover -s tests -v
python3 -m compileall -q tools multi_image
python3 tools/labctl.py --dry-run activate aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa
```

Tests check image-header bounds, corruption isolation, output protection, hash validation, and stop-on-error ordering before reset. They do not validate MCUboot flash behavior. See VALIDATION.md for actual results.

## Git use

The source files are included directly in this repository. Clone the training
repository, then open this project directory:

```bash
git clone https://github.com/shweatank/mirafra_zephyr.git
cd mirafra_zephyr/examples/mcuboot/integration/techdhaba-mcuboot-integration
```

The original embedded Git history bundle is omitted. The application, configuration,
build tools, documentation and tests remain available as source files.
