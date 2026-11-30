# Sensor-state capstone with queue, zbus and fault policy

Class A: complete standalone application.
Target: qemu_cortex_m3; reference Zephyr v4.2.0. Native simulation validation is separately recorded in validation/.

## Build/run
```sh
west build -p always -b qemu_cortex_m3 projects/30_sensor_capstone -d build/30_sensor_capstone
west build -d build/30_sensor_capstone -t run
```
Read the commented source, CMakeLists.txt and prj.conf. No overlay is needed unless this folder supplies one or explicitly requests board adaptation.

## Expected behavior, not a captured result
Five synthetic samples produce state reports; seq 3 is invalid and must not assert an alarm.

## Exercise and acceptance
Replace synthetic acquisition with I2C, then add BLE and persistence one adapter at a time. Add regression tests for invalid samples and exact threshold.

## Debugging
Check every return value and configuration warning. Use matching ELF/.config/DTS. The source defines thread/ISR context in comments; do not move blocking calls into callbacks without checking their execution context.

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/30_sensor_capstone_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

