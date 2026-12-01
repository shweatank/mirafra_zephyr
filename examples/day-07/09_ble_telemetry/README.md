# Eight-byte encrypted BLE notifications

Enable notifications for UUID 78d70002-3940-4fd4-9b46-7b6e3250a111 after pairing. Sequence uint32 and signed temperature int32 are little-endian. L2 encryption is a lab baseline; no MITM/operator authorization or bonding persistence is claimed.

## Build

Activate the Zephyr workspace environment and set the absolute `TD_DAY7` path as
shown in [SETUP.md](../SETUP.md). Run from the west workspace root:

```sh
west build -p always -b nrf52840dk/nrf52840 "$TD_DAY7/09_ble_telemetry" -d build/day7-09_ble_telemetry
```

## Read the source

Start at [src/main.c](src/main.c), then inspect [prj.conf](prj.conf) and the local
CMake file. Shared logic/adapters are in [common](../common).

## Verify

Record the target, generated `.config` and `zephyr.dts`, return codes and serial
output. For simulator applications use `zephyr.exe -stop_at=N` with a suitable
simulated duration. For hardware use `west flash -d BUILD_DIRECTORY` with the
correct probe and monitor the configured console.

See [VALIDATION.md](../VALIDATION.md) for actual checks. Board wiring, timing,
radio operation, MCUboot recovery and physical power behavior require hardware
verification. [LAB_GUIDE.md](../LAB_GUIDE.md) gives exercises and evidence.
