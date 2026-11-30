# Threads, priorities and starvation

## Objective
Observe two independently created threads and compare sleeping with busy work.

## Target and prerequisites
QEMU. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- K_THREAD_DEFINE creates a thread without a call from main.
- Lower numerical preemptive priority values mean higher scheduling priority.
- Sleeping blocks a thread; a CPU-bound high-priority thread can starve lower priorities.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
```sh
west build -p always -b qemu_cortex_m3 projects/03_threads -d build/03_threads
west build -d build/03_threads -t run
```



## Expected behavior (not a captured result)
Main and worker messages interleave; exact ordering is scheduler-dependent.

## Experiment and acceptance criteria
Make worker CPU-bound for a bounded interval, then compare progress. Do not claim printf timestamps are an accurate latency benchmark.

## Reference
https://docs.zephyrproject.org/4.2.0/kernel/services/threads/index.html

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/03_threads_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

