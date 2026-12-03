# Boot, setup and first application

## Objective
Build a small application and trace reset-to-main conceptually.

## Target and prerequisites
QEMU. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- Reset enters architecture startup; initialized data and zeroed BSS precede normal application execution.
- Kernel initialization runs registered initialization routines; main executes as a thread.
- west coordinates workspace and build tools; CMake, Kconfig and devicetree serve different roles.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
```sh
west build -p always -b qemu_cortex_m3 projects/01_boot -d build/01_boot
west build -d build/01_boot -t run
```



## Expected behavior (not a captured result)
Entry message followed by heartbeats 0 through 4. Timing is approximate.

## Experiment and acceptance criteria
Set a breakpoint at main; identify the reset symbol from the ELF rather than assuming a name. Explain why other threads can outlive main.

## Reference
https://docs.zephyrproject.org/4.2.0/develop/application/index.html

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/01_boot_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

