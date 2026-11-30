# Spinlock-protected shared state

Class A: complete standalone application.
Target: qemu_cortex_m3; reference Zephyr v4.2.0. Native simulation validation is separately recorded in validation/.

## Build/run
```sh
west build -p always -b qemu_cortex_m3 projects/32_spinlock -d build/32_spinlock
west build -d build/32_spinlock -t run
```
Read the commented source, CMakeLists.txt and prj.conf. No overlay is needed unless this folder supplies one or explicitly requests board adaptation.

## Expected behavior, not a captured result
snapshot=1

## Exercise and acceptance
Keep lock hold time bounded. Never sleep or log while holding it. An SMP test requires an actual SMP-capable board/configuration.

## Debugging
Check every return value and configuration warning. Use matching ELF/.config/DTS. The source defines thread/ISR context in comments; do not move blocking calls into callbacks without checking their execution context.

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/32_spinlock_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

