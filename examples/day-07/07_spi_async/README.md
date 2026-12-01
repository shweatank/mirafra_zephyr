# SPI callback and persistent buffer ownership

Requires CONFIG_SPI_ASYNC and driver async support. Zephyr 4.2 uses spi_transceive_cb(spi.bus, &spi.config, ...). Edit the SPI overlay and command first.

## Build

Activate the Zephyr workspace environment and set the absolute `TD_DAY7` path as
shown in [SETUP.md](../SETUP.md). Run from the west workspace root:

```sh
west build -p always -b YOUR_BOARD "$TD_DAY7/07_spi_async" -d build/day7-07_spi_async
```

First edit and copy `app.overlay.example` to `app.overlay`. `YOUR_BOARD` is a required substitution; the template deliberately cannot select nonexistent hardware.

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
