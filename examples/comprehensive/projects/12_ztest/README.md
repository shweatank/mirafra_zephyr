# Unit testing with ztest and Twister

## Objective
Check boundary behavior of a pure temperature alarm function.

## Target and prerequisites
QEMU. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- Separate deterministic policy from hardware I/O.
- Tests should exercise thresholds, invalid input and state changes.
- Twister discovers testcase.yaml and builds/runs chosen platform tests.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
```sh
west build -p always -b qemu_cortex_m3 projects/12_ztest -d build/12_ztest
west build -d build/12_ztest -t run
```

No application main is needed: ztest owns the test entry. Run: west twister -T projects/12_ztest -p qemu_cortex_m3 --inline-logs. CMake includes the local include directory.

## Expected behavior (not a captured result)
Three boundary tests pass if the comparison is >= 30000.

## Experiment and acceptance criteria
Change >= to > and verify that the exact-threshold test fails. Add hysteresis as a separate stateful function with transition tests.

## Reference
https://docs.zephyrproject.org/4.2.0/develop/test/ztest.html

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/12_ztest_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

