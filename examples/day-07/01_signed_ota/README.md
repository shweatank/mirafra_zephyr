# Signed MCUboot image and BLE SMP update

Build with sysbuild; local ECDSA key required. Test boot confirmation and intentional failure/reset/revert. BLE requires link encryption; Just Works pairing does not authenticate an operator.

## Build

Activate the Zephyr workspace environment and set the absolute `TD_DAY7` path as
shown in [SETUP.md](../SETUP.md). Run from the west workspace root:

```sh
python3 "$TD_DAY7/tools/build_ota.py" --workspace "$PWD" --key "$TD_LAB_KEY" --version 1.0.0 --build-dir "$PWD/build/day7-v1"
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
