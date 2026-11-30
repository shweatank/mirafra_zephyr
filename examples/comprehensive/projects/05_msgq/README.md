# Message queues and backpressure

## Objective
Pass copied sensor records between a producer and a consumer.

## Target and prerequisites
QEMU. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- A message queue stores fixed-size copies, not arbitrary object ownership.
- Choose explicitly whether full queues block, drop or overwrite elsewhere.
- A semaphore conveys availability but does not itself store a data record.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
```sh
west build -p always -b qemu_cortex_m3 projects/05_msgq -d build/05_msgq
west build -d build/05_msgq -t run
```



## Expected behavior (not a captured result)
Some records are consumed; a sufficiently slow consumer causes explicit drops.

## Experiment and acceptance criteria
Use K_FOREVER instead of a timeout and compare producer delay. Account for produced=consumed+dropped+queued.

## Reference
https://docs.zephyrproject.org/4.2.0/kernel/services/data_passing/message_queues.html

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/05_msgq_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

