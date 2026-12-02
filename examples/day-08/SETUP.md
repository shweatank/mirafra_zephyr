# Day 8 setup

## Release and tools

Use a Zephyr **v4.2.0** workspace and its pinned modules. The published native
checks use Linux x86-64 with host GCC. Native examples do not require an Arm SDK.
Physical targets and QEMU need an appropriate Zephyr SDK/toolchain and, where
applicable, a probe/debug server.

Official setup: https://docs.zephyrproject.org/4.2.0/develop/getting_started/index.html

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
export TD_DAY8="$PWD/mirafra_zephyr/examples/day-08"
export ZEPHYR_TOOLCHAIN_VARIANT=host
```

On an existing release-pinned workspace, set `TD_DAY8` to the absolute path of
this folder. Do not change a working manifest without reviewing its project
impact. Run commands below from the **west workspace root**.

## Build one app

```sh
west build -p always -b native_sim/native/64 "$TD_DAY8/01_custom_i2c_driver" -d build/day8-driver
build/day8-driver/zephyr/zephyr.exe -no-rt -stop_at=3
```

Returning from `main()` does not stop Zephyr's idle thread. `-stop_at` terminates
the simulation after that many simulated seconds. `-no-rt` advances simulation
time without waiting for the same wall-clock duration.

The driver apps carry native board fragments with two synthetic devices. Their
CMake files add `common` to DTS_ROOT so Zephyr finds the custom YAML binding.
`CONFIG_EMUL` selects the peripheral emulator source on the native target.
No physical peripheral, radio, DMA or power measurement is implied.

## Run all native apps and both suites

```sh
python3 "$TD_DAY8/tools/build_native.py" --workspace "$PWD" \
  --build-root "$PWD/build/day8-all" --run
```

The script builds each app independently, keeps build/run logs and writes a
results.json under the selected build root. It runs application 09 with fatal
injection **disabled**. It sets the host toolchain only for these native builds.

## Driver and policy tests

```sh
west build -p always -b native_sim/native/64 "$TD_DAY8/tests/driver" -d build/day8-driver-test
build/day8-driver-test/zephyr/zephyr.exe
west build -p always -b native_sim/native/64 "$TD_DAY8/tests/policy" -d build/day8-policy-test
build/day8-policy-test/zephyr/zephyr.exe
python3 zephyr/scripts/twister -T "$TD_DAY8/tests" -p native_sim/native/64 --inline-logs
python3 "$TD_DAY8/tools/run_host_checks.py"
```

The first two commands directly execute native Ztest suites. Twister's launcher
also needs its release-specific Python dependencies and an environment that
permits its local multiprocessing socket. See VALIDATION.md for the difference
between direct execution and a Twister result.

## Safe default and intentional fatal variant

The default app 09 prints guidance. The explicit lab variant invokes `k_panic()`:

```sh
west build -p always -b native_sim/native/64 "$TD_DAY8/09_fault_debug" -d build/day8-fatal -- \
  -DEXTRA_CONF_FILE=fatal.conf
# Attach host GDB to the produced native executable before continuing the lab.
# The fatal event is intentional and is not a successful normal-run result.
```

Zephyr 4.2 uses `CONFIG_DEBUG=y` and `CONFIG_DEBUG_OPTIMIZATIONS=y`. It does not
define `CONFIG_DEBUG_INFO`. Inspect the generated `.config` and retain the exact
ELF/executable. A Cortex-M target uses its matching cross GDB and runner/server.
Read [tools/day8-debug.gdb](tools/day8-debug.gdb).

## Optional supported-target diagnostics

The thread analyzer fragment is for a non-ARCH_POSIX target with support:

```sh
unset ZEPHYR_TOOLCHAIN_VARIANT
west build -p always -b YOUR_SUPPORTED_BOARD "$TD_DAY8/08_diagnostics" -d build/day8-target-diag -- \
  -DEXTRA_CONF_FILE=analyzer.conf
```

The v4.2 analyzer Kconfig excludes native_sim. The optional coredump lab needs
architecture/backend support as explained in [tools/COREDUMP.md](tools/COREDUMP.md).
Do not apply these fragments to a target whose dependencies cannot be met.

## Porting the synthetic driver

The custom compatible identifies a **training register device**, with identity
0xA5 at register 0x00 and an unsigned sample byte at 0x01. The RW612 P3T1755 has
its own real sensor protocol and driver; it is not this training peripheral.
For a physical driver use the actual datasheet, pinctrl, bus addressing, init
order, PM actions, timeout behavior and API contract. Keep source/config/data
separation and repeat failure/instance tests for the port.

Use the Day 7 pack for the real RW612 sensor and BLE/OTA routes. Day 8's default
capstone focuses on the tested driver/acquisition/queue path.
