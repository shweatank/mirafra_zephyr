# Day 7 setup and commands

Use Ubuntu 22.04 or a compatible Linux host with Git, Python 3, CMake, Ninja,
a compiler and the official Zephyr build dependencies. The native simulator
requires Linux host libraries. Install a **Zephyr 4.2 compatible SDK** for the
Arm targets; the host toolchain is enough for the 64-bit native simulator.
Do not assume an older SDK provides the compiler required by a newer release.

Official setup: https://docs.zephyrproject.org/4.2.0/develop/getting_started/index.html

## New workspace

Run these from a parent directory where you want the workspace:

```sh
python3 -m venv .venv
. .venv/bin/activate
pip install west
west init -m https://github.com/zephyrproject-rtos/zephyr --mr v4.2.0 td-zephyr
cd td-zephyr
west update
west zephyr-export
pip install -r zephyr/scripts/requirements.txt
git clone https://github.com/shweatank/mirafra_zephyr.git
export TD_DAY7="$PWD/mirafra_zephyr/examples/day-07"
```

`west update` fetches the release-pinned modules, including MCUboot and the SoC
HAL. Follow official SDK installation for your host. On an existing workspace,
keep its version consistent rather than changing its manifest without review.
All commands below run from the **west workspace root**. `TD_DAY7` must be an
absolute path. Build output is outside the training repository.

## Native examples

```sh
export ZEPHYR_TOOLCHAIN_VARIANT=host
west build -p always -b native_sim/native/64 "$TD_DAY7/02_pipeline" -d build/day7-pipeline
build/day7-pipeline/zephyr/zephyr.exe -stop_at=5
west build -p always -b native_sim/native/64 "$TD_DAY7/08_nvs_settings" -d build/day7-nvs
build/day7-nvs/zephyr/zephyr.exe -flash="$PWD/build/day7-nvs.bin" -stop_at=1
build/day7-nvs/zephyr/zephyr.exe -flash="$PWD/build/day7-nvs.bin" -stop_at=1
west build -p always -b native_sim/native/64 "$TD_DAY7/11_runtime_pm" -d build/day7-pm
build/day7-pm/zephyr/zephyr.exe -stop_at=4
west build -p always -b native_sim/native/64 "$TD_DAY7/13_dt_driver" -d build/day7-driver
build/day7-driver/zephyr/zephyr.exe -stop_at=1
west build -p always -b native_sim/native/64 "$TD_DAY7/14_update_coordination" -d build/day7-coordination
build/day7-coordination/zephyr/zephyr.exe -stop_at=2
```

Use `-stop_at` to terminate a simulation; returning from `main()` does not stop
the Zephyr idle thread. Do not use `-flash_erase` between persistence runs.

## Arm targets and RW612 monitor

Leave the native host-toolchain setting before an Arm build:

```sh
unset ZEPHYR_TOOLCHAIN_VARIANT
west boards | rg 'frdm_rw612|nrf52840dk|qemu_cortex_m3'
west build -p always -b frdm_rw612/rw612 "$TD_DAY7/03_sensor" -d build/day7-sensor
west flash -d build/day7-sensor --runner linkserver
west build -p always -b frdm_rw612/rw612 "$TD_DAY7/04_i2c_sync" -d build/day7-i2c
```

The supplied RW612 overlay names the board's existing `p3t1755` sensor. Inspect
`build/day7-sensor/zephyr/zephyr.dts` to check the enabled bus, address and alias.
LinkServer, probe support and board jumpers must already be configured.

Monitor with real sensor, BLE and NVS adapters:

```sh
west build -p always -b frdm_rw612/rw612 "$TD_DAY7/02_pipeline" -d build/day7-monitor -- \
  -DEXTRA_CONF_FILE="real-sensor.conf;persistent-ble.conf"
```

This is a board integration build, not a promise of RW612 hardware validation.
The board's BLE controller/firmware and flash driver must be ready. Its
`storage_partition` is reserved exclusively for this application. No filesystem
or other application may mount/write the same region. Baseline settings are
fixed after startup; use application 08 to practice changing and restoring them.

## Signed boot and OTA reference route

Use **nrf52840dk/nrf52840** for the baseline (the upstream v4.2 SMP BLE sample lists
this target). Do not assume the RW612 has the same boot layout or BLE image
update support. `01_signed_ota` is a small independent SMP server with a bounded
local health gate; it does not mount LittleFS or expose storage erase commands.

Create a disposable local key outside Git and keep the same key for both images:

```sh
mkdir -p keys
TD_LAB_KEY="$PWD/keys/day7-ec256.pem"
# Generate once only; do not overwrite an existing key for an installed bootloader.
python3 bootloader/mcuboot/scripts/imgtool.py keygen -k "$TD_LAB_KEY" -t ecdsa-p256
chmod 600 "$TD_LAB_KEY"
python3 "$TD_DAY7/tools/build_ota.py" --workspace "$PWD" --key "$TD_LAB_KEY" \
  --version 1.0.0 --build-dir "$PWD/build/day7-v1" --flash
python3 "$TD_DAY7/tools/build_ota.py" --workspace "$PWD" --key "$TD_LAB_KEY" \
  --version 2.0.0 --build-dir "$PWD/build/day7-v2"
```

`--flash` is used **only for initial installation**. Transfer the v2
`zephyr.signed.bin` over BLE to preserve the installed baseline for the OTA test.
The script prints the actual signed image path after verifying its signature.
The staged app is named `day7_smp`; use `domains.yaml` to resolve domains.

Use the Nordic **nRF Connect Device Manager** mobile client or a compatible SMP
BLE client. Scan for `TD-Day7-OTA`, pair/encrypt the link, upload v2, select test
mode, and reset. Inspect image state before and after the health gate confirms.
The service UUID is advertised by the firmware; client UI wording varies by
client version. Encryption with Just Works pairing does not authorize an operator
or provide MITM protection. Add authenticated pairing/provisioning for a product.

To build a failing candidate, keep the same key and use a different version:

```sh
python3 "$TD_DAY7/tools/build_ota.py" --workspace "$PWD" --key "$TD_LAB_KEY" \
  --version 3.0.0 --build-dir "$PWD/build/day7-v3-fail" --fail-health
```

Upload as a **test** image. It remains unconfirmed, then explicitly resets. A
swap/test configuration can revert on the next boot. Overwrite-only mode cannot
provide this recovery. An installed v1/v2 that was confirmed is not erased by
this exercise. Use a watchdog in a real system for a candidate that hangs before
it can request reset.

Local negative verification (does not flash or upload anything):

```sh
python3 "$TD_DAY7/tools/image_negative_tests.py" \
  --imgtool "$PWD/bootloader/mcuboot/scripts/imgtool.py" \
  --key "$TD_LAB_KEY" --image build/day7-v2/day7_smp/zephyr/zephyr.signed.bin
```

## Tests

```sh
python3 "$TD_DAY7/tools/run_host_checks.py"
west build -p always -b native_sim/native/64 "$TD_DAY7/tests/alarm" -d build/day7-alarm
build/day7-alarm/zephyr/zephyr.exe
python3 zephyr/scripts/twister -T "$TD_DAY7/tests/alarm" -p native_sim/native/64 --inline-logs
```

Twister requires Zephyr's test dependencies. Inspect `twister-out` for actual
results; a checked-in testcase file is not evidence that it ran.

## MQTT TLS extension

Application 10 requires real network provisioning and a broker you control:

```sh
python3 "$TD_DAY7/tools/prepare_ca.py" /path/to/trusted-public-CA.pem \
  "$TD_DAY7/10_mqtt_tls/src/ca_certificate.inc"
# Create 10_mqtt_tls/local.conf with CONFIG_TD_MQTT_HOST="your.broker.example"
# and your board-specific network settings. Keep credentials out of Git.
west build -p always -b YOUR_NETWORK_BOARD "$TD_DAY7/10_mqtt_tls" -d build/day7-mqtt -- \
  -DEXTRA_CONF_FILE=local.conf
```

Provision a valid device clock before TLS validation. CA trust, hostname/SNI and
peer verification remain enabled. This example does not silently disable
certificate validation or claim that DHCP alone joins a Wi-Fi network.
