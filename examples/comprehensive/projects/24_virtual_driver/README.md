# Devicetree-backed virtual device driver

Class A: complete standalone application.
Target: qemu_cortex_m3; reference Zephyr v4.2.0. Native simulation validation is separately recorded in validation/.

## Build/run
```sh
west build -p always -b qemu_cortex_m3 projects/24_virtual_driver -d build/24_virtual_driver
west build -d build/24_virtual_driver -t run
```
Read the commented source, CMakeLists.txt and prj.conf. No overlay is needed unless this folder supplies one or explicitly requests board adaptation.

## Expected behavior, not a captured result
virtual counter=7 from its devicetree initial-value.

## Exercise and acceptance
Change initial-value to 9 and adjust the acceptance test. Add two nodes and prove per-instance state separation.

## Debugging
Check every return value and configuration warning. Use matching ELF/.config/DTS. The source defines thread/ISR context in comments; do not move blocking calls into callbacks without checking their execution context.

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/24_virtual_driver_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

