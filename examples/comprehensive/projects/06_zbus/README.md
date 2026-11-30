# zbus and decoupled modules

## Objective
Publish a synthetic temperature record to a listener.

## Target and prerequisites
QEMU. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- Publishers depend on a channel contract rather than a consumer implementation.
- A listener runs synchronously in publisher context; keep it short and nonblocking.
- A subscriber receives channel notifications; use message subscribers when individual copies are needed.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
```sh
west build -p always -b qemu_cortex_m3 projects/06_zbus -d build/06_zbus
west build -d build/06_zbus -t run
```



## Expected behavior (not a captured result)
Each publication invokes the listener before the publication returns.

## Experiment and acceptance criteria
Add a second listener. Move slow work to a subscriber thread. Explain why reading a channel later may return its latest value rather than a historic sample.

## Reference
https://docs.zephyrproject.org/4.2.0/services/zbus/index.html

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/06_zbus_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

