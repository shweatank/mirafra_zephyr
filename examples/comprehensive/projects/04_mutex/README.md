# Mutex ownership and priority inheritance

## Objective
Protect a shared counter and observe mutex-protected updates.

## Target and prerequisites
QEMU. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- Mutexes provide ownership and support priority inheritance; semaphores signal or count resources.
- Keep critical sections short and avoid slow I/O while holding a lock.
- This starter verifies exclusion; the three-task inversion experiment is an extension.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
```sh
west build -p always -b qemu_cortex_m3 projects/04_mutex -d build/04_mutex
west build -d build/04_mutex -t run
```



## Expected behavior (not a captured result)
counter=2000 after both workers signal completion.

## Experiment and acceptance criteria
Extend with Low holding the mutex, High blocking on it, and Medium doing bounded CPU work. Timestamp lock/request/release and explain inherited priority. An unlocked run is not guaranteed to fail.

## Reference
https://docs.zephyrproject.org/4.2.0/kernel/services/synchronization/mutexes.html

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/04_mutex_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

