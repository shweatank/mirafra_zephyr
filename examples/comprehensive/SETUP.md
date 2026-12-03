# Setup: Zephyr 4.2 workshop
Use a supported Ubuntu host (or follow the official macOS/Windows guide). Install Git, CMake, Ninja, Python virtual environment tools and the Zephyr SDK/toolchain dependencies from the versioned Getting Started guide. The archive does not bundle Zephyr or its SDK.

## Create an isolated workspace
```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install west
west init -m https://github.com/zephyrproject-rtos/zephyr --mr v4.2.0 zephyr-workspace
cd zephyr-workspace
west update
west zephyr-export
python -m pip install -r zephyr/scripts/requirements.txt
```
Install a compatible Zephyr SDK using the official v4.2.0 guide. Do not assume an older SDK from a previous project supports this release.
Extract the workshop into zephyr-workspace/techdhaba-workshop and run build commands from that folder, keeping the virtual environment active. Confirm west topdir and west list before builds.

## Boards
Kernel labs: qemu_cortex_m3, requiring the Zephyr-compatible QEMU installation.
Hardware baseline: nrf52840dk/nrf52840. STM32F407 Discovery may be used for GPIO/I2C after checking the board DTS. FRDM-RW612 requires its own board target, probe, pin mapping, controller configuration and flash layout; it is not claimed as tested.

## Build isolation
Always use the specified per-project build folder and -p always when changing boards or configuration. Generated zephyr.dts describes the resolved hardware; .config records selected software. Inspect both when debugging missing devices.

## Actual validation route used here
The source tag v4.2.0 resolved to commit 413b789deb391d3a37d06b463288a5fe765ee57e. Kernel applications were built with the host toolchain on native_sim/native/64. Detailed per-project results, configure/build logs and console transcripts are in validation/.
No physical board, BLE radio, analog, flash update, power measurement, Rust toolchain or QEMU execution was tested. Passing native simulation does not prove these behaviors.

## Native simulator reproduction
After installing build dependencies and setting ZEPHYR_BASE to the pinned checkout:
```sh
export ZEPHYR_TOOLCHAIN_VARIANT=host
cmake -S projects/01_boot -B build/native_boot -GNinja -DBOARD=native_sim/native/64 -DZEPHYR_MODULES=
cmake --build build/native_boot
build/native_boot/zephyr/zephyr.exe -no-color -stop_at=6
```
The empty module list is intentional for the hardware-independent examples; do not copy it into hardware or external-module projects. A host build needs a usable host gcc and native simulator prerequisites. Regular user builds may use west from a fully initialized workspace.
