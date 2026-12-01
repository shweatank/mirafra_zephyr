# Balanced runtime PM get and put

A virtual device prints suspend/resume actions. It demonstrates reference balancing and does not measure or change physical current.

## Build

Activate the Zephyr workspace environment and set the absolute `TD_DAY7` path as
shown in [SETUP.md](../SETUP.md). Run from the west workspace root:

```sh
west build -p always -b native_sim/native/64 "$TD_DAY7/11_runtime_pm" -d build/day7-11_runtime_pm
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
