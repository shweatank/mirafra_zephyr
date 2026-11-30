# Dynamic thread creation and joining

Class A: complete standalone application.
Target: qemu_cortex_m3; reference Zephyr v4.2.0. Native simulation validation is separately recorded in validation/.

## Build/run
```sh
west build -p always -b qemu_cortex_m3 projects/21_dynamic_threads -d build/21_dynamic_threads
west build -d build/21_dynamic_threads -t run
```
Read the commented source, CMakeLists.txt and prj.conf. No overlay is needed unless this folder supplies one or explicitly requests board adaptation.

## Expected behavior, not a captured result
result=42 after a successful join.

## Exercise and acceptance
Delay worker startup and show input remains valid until join; do not reuse a live stack/object for another thread.

## Debugging
Check every return value and configuration warning. Use matching ELF/.config/DTS. The source defines thread/ISR context in comments; do not move blocking calls into callbacks without checking their execution context.

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/21_dynamic_threads_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

