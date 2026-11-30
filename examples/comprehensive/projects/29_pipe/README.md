# Pipe stream API in Zephyr 4.2

Class A: complete standalone application.
Target: qemu_cortex_m3; reference Zephyr v4.2.0. Native simulation validation is separately recorded in validation/.

## Build/run
```sh
west build -p always -b qemu_cortex_m3 projects/29_pipe -d build/29_pipe
west build -d build/29_pipe -t run
```
Read the commented source, CMakeLists.txt and prj.conf. No overlay is needed unless this folder supplies one or explicitly requests board adaptation.

## Expected behavior, not a captured result
write=4 read=4 match=1

## Exercise and acceptance
Request more bytes than available and handle the returned length. Do not use obsolete k_pipe_put/get signatures for new examples.

## Debugging
Check every return value and configuration warning. Use matching ELF/.config/DTS. The source defines thread/ISR context in comments; do not move blocking calls into callbacks without checking their execution context.

## Release correction
CONFIG_PIPES=y selects the deprecated pipe implementation in v4.2.0. This project uses CONFIG_PIPES=n and the new k_pipe_write/k_pipe_read APIs available with multithreading.

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/29_pipe_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

