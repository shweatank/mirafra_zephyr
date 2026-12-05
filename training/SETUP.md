# Zephyr v4.2.0 course setup

TechDhaba · Prashant Soni

The reference source is Zephyr **v4.2.0**, commit
`413b789deb391d3a37d06b463288a5fe765ee57e`. This is a reproducible teaching
baseline, not a claim that it is the newest release or an LTS.

## 1. Install host tools

Follow the [versioned Getting Started guide](https://docs.zephyrproject.org/4.2.0/develop/getting_started/index.html)
for your OS. Install Git, Python with venv, CMake, Ninja, a compatible Zephyr
SDK/toolchain, and the board's flashing/debugging tools. Use the guide's supported
versions rather than assuming the SDK from an older workshop is compatible.

Linux/macOS shell:

```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install west
west init -m https://github.com/zephyrproject-rtos/zephyr --mr v4.2.0 zephyr-workspace
cd zephyr-workspace
west update
west zephyr-export
python -m pip install -r zephyr/scripts/requirements.txt
git clone https://github.com/shweatank/mirafra_zephyr.git techdhaba-training
export TD_REPO="$PWD/techdhaba-training"
export ZEPHYR_BASE="$PWD/zephyr"
```

On Windows use the supported Windows setup in the official guide. Activate with
`.venv\Scripts\Activate.ps1`, and set `$env:TD_REPO` / `$env:ZEPHYR_BASE` to the
absolute paths. Replace shell variable syntax in the lesson commands accordingly.
native_sim is a Linux route. Windows users can use a supported Linux environment
or use QEMU/physical targets appropriate to the project. macOS users should use a
supported Linux route for native_sim rather than expecting its Linux host build
to run unchanged.

The topic-series branch is `training/topic-series-2026-12`. If it has not been
merged into main, select it after cloning:

```sh
git -C "$TD_REPO" switch training/topic-series-2026-12
git -C "$ZEPHYR_BASE" describe --tags --always
west topdir
west list
west boards | rg 'stm32f4_disco|frdm_rw612|native_sim|qemu_cortex_m3'
```

`rg` is ripgrep. You can instead inspect `west boards` output directly.

## 2. Choose the correct execution route

| Route | Target in this course | Requirement | What it can establish |
| --- | --- | --- | --- |
| Linux native simulator | `native_sim/native/64` | 64-bit host GCC and native build prerequisites | Kernel/software behavior and simulated devices |
| STM32F407 Discovery | `stm32f4_disco` | Arm toolchain, ST-LINK/OpenOCD, board and wiring | Actual wired peripheral behavior after execution |
| FRDM-RW612 | `frdm_rw612` | Arm toolchain, supported probe, matching NXP HAL and radio blob | BLE/Wi-Fi behavior after radio setup and execution |
| Cortex-M3 emulator | `qemu_cortex_m3` | Compatible Arm toolchain, QEMU and required modules | Architecture-specific and bootloader experiments |

The board metadata also names STM32F407 as `stm32f4_disco/stm32f407xx`.
The short `stm32f4_disco` target used in these commands selects its sole SoC.

## 3. Run the first portable example

From the west workspace root:

```sh
west build -p always -b native_sim/native/64 "$TD_REPO/training/01-overview/examples/minimal" -d build/td-overview
build/td-overview/zephyr/zephyr.exe -no-color -stop_at=8
```

For the independent host-toolchain route used during this delivery:

```sh
export ZEPHYR_TOOLCHAIN_VARIANT=host
cmake -S "$TD_REPO/training/01-overview/examples/minimal" -B build/td-overview-host -GNinja -DBOARD=native_sim/native/64 -DZEPHYR_MODULES=
cmake --build build/td-overview-host
build/td-overview-host/zephyr/zephyr.exe -no-color -stop_at=8
```

The empty `ZEPHYR_MODULES` value is suitable only for these selected native
examples. Do not copy it into hardware, BLE or MCUboot builds that need external
modules. Local policy modules are added explicitly by their consumer CMake file.

## 4. Run a physical LED example

```sh
west build -p always -b stm32f4_disco "$TD_REPO/training/21-gpio/examples/minimal" -d build/td-led
west flash -d build/td-led
```

The on-board green LED is PD12. The user button is PA0. Use the specific
per-project README for any other peripheral. The default Zephyr console uses
USART2 PA2/PA3 at 115200 8N1. An older STM32F4 Discovery ST-LINK connection does
not guarantee a routed UART virtual COM port. Use a verified compatible 3.3 V
USB-UART connection and common ground when required.

For custom drivers, read their included module guides before flashing. The
private UART driver deliberately disables the normal serial console to give
USART2 one owner.

## 5. BLE prerequisites

Follow the exact [v4.2.0 FRDM-RW612 board guide](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst).
After west update, obtain its required licensed radio blob through:

```sh
west blobs fetch hal_nxp
west build -p always -b frdm_rw612 "$TD_REPO/training/33-ble/examples/minimal" -d build/td-ble
west flash -d build/td-ble
```

Confirm the matching HAL revision, blob file, probe configuration and console
connection. STM32F407 Discovery has no built-in BLE or Wi-Fi radio.

## 6. Persistent native flash

Use a different backing file for each application. Run the same executable twice
with that same file to test restart behavior:

```sh
build/td-storage/zephyr/zephyr.exe -no-color -stop_at=8 -flash=/absolute/path/to/td-storage.bin
```

Keep simulator flash files out of Git. `-flash_erase` intentionally erases the
simulated contents. Do not use it on the second run of a persistence exercise.

## 7. Read failures by stage

| Symptom | First evidence to inspect |
| --- | --- |
| Unknown CONFIG symbol | Application/module Kconfig and the pinned Zephyr source |
| Binding property error | YAML binding and resolved node input |
| Undefined device symbol | Node status, driver Kconfig, CMake source selection |
| Wrong pin or UART | Resolved `zephyr.dts`, pinctrl and actual board wiring |
| Receive loss | Buffer lifetime, queue capacity, ownership and drop counters |
| Cannot flash | Runner, probe, board target and probe permissions |
| No serial output | Console chosen node, disabled console configuration, adapter and baud |

Record command, board, source revision, resolved configuration, actual output,
and the condition you injected. Keep expected observations separate from captured
results.
