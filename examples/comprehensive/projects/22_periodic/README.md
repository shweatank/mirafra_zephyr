# Absolute periodic deadlines and overruns

Class A: complete standalone application.
Target: qemu_cortex_m3; reference Zephyr v4.2.0. Native simulation validation is separately recorded in validation/.

## Build/run
```sh
west build -p always -b qemu_cortex_m3 projects/22_periodic -d build/22_periodic
west build -d build/22_periodic -t run
```
Read the commented source, CMakeLists.txt and prj.conf. No overlay is needed unless this folder supplies one or explicitly requests board adaptation.

## Expected behavior, not a captured result
Five releases roughly 100 ms apart; actual lateness depends on target/load.

## Exercise and acceptance
Make work exceed the period. Implement a documented skip-or-catch-up policy and measure with cycle counters rather than printf alone.

## Debugging
Check every return value and configuration warning. Use matching ELF/.config/DTS. The source defines thread/ISR context in comments; do not move blocking calls into callbacks without checking their execution context.

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/22_periodic_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

