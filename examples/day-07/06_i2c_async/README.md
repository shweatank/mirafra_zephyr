# I2C callback and persistent buffer ownership

Requires an I2C driver implementing the callback API. ENOSYS/ENOTSUP at submission can be a valid result on an unsupported driver. All messages and buffers remain alive until completion. A wait deadline does not cancel DMA.

## Build

Activate the Zephyr workspace environment and set the absolute `TD_DAY7` path as
shown in [SETUP.md](../SETUP.md). Run from the west workspace root:

```sh
west build -p always -b frdm_rw612/rw612 "$TD_DAY7/06_i2c_async" -d build/day7-06_i2c_async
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
