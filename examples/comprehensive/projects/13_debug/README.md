# Debugging, logging and controlled failure

## Objective
Debug a predictable assertion and inspect the failing state.

## Target and prerequisites
QEMU. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- Debug information and optimization settings must exist in the selected release.
- Assert/fatal output is evidence; do not label every failure a HardFault.
- On hardware, use a matching debug probe and the board runner.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
```sh
west build -p always -b qemu_cortex_m3 projects/13_debug -d build/13_debug
west build -d build/13_debug -t run
```

Expected outcome is failure. For QEMU: start the built application with the debugserver target and connect a matching GDB to the advertised endpoint; use the ELF from this build. For hardware: west debug -d build/13_debug. Confirm supported runners with west debug --context.

## Expected behavior (not a captured result)
An intentional assertion failure after approximately two seconds; exact fatal output is architecture-dependent.

## Experiment and acceptance criteria
Inspect measured before failure. Correct the assertion and compare behavior. For an STM32 HardFault extension, inspect CFSR/HFSR and the exception stack on real Cortex-M hardware.

## Reference
https://docs.zephyrproject.org/4.2.0/develop/debug/index.html

## Release correction
Zephyr v4.2.0 uses CONFIG_DEBUG=y; CONFIG_DEBUG_INFO is undefined in this release. CONFIG_DEBUG_OPTIMIZATIONS selects the debug optimization mode. Inspect generated flags and ELF debug sections rather than inferring symbols from a configuration name.

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/13_debug_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

