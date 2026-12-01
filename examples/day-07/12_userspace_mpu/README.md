# User thread, memory domain and object permission

Creates a stopped K_USER thread, assigns a shared partition, grants semaphore access, then starts it. Optional fault.conf deliberately accesses supervisor memory; inspect the fault log and registers. Requires a userspace-capable target/toolchain.

## Build

Activate the Zephyr workspace environment and set the absolute `TD_DAY7` path as
shown in [SETUP.md](../SETUP.md). Run from the west workspace root:

```sh
west build -p always -b qemu_cortex_m3 "$TD_DAY7/12_userspace_mpu" -d build/day7-12_userspace_mpu
```

Build the allowed-access case first. Then add `-- -DEXTRA_CONF_FILE=fault.conf` to intentionally trigger a protection fault. Use a debugger to inspect the offending PC and fault-status registers.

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
