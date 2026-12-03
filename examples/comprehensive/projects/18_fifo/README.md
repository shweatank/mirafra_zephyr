# FIFO pointer lifetime and ownership

Class A: complete standalone application.
Target: qemu_cortex_m3; reference Zephyr v4.2.0. Native simulation validation is separately recorded in validation/.

## Build/run
```sh
west build -p always -b qemu_cortex_m3 projects/18_fifo -d build/18_fifo
west build -d build/18_fifo -t run
```
Read the commented source, CMakeLists.txt and prj.conf. No overlay is needed unless this folder supplies one or explicitly requests board adaptation.

## Expected behavior, not a captured result
FIFO yields 10, 11, 12.

## Exercise and acceptance
Explain why enqueueing one item twice before removing it corrupts the ownership contract. Compare LIFO order using a separate object.

## Debugging
Check every return value and configuration warning. Use matching ELF/.config/DTS. The source defines thread/ISR context in comments; do not move blocking calls into callbacks without checking their execution context.

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/18_fifo_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

