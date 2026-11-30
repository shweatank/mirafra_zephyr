# Timer callbacks and deferred work

## Objective
Move work from timer expiry context into a workqueue thread.

## Target and prerequisites
QEMU. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- Timer expiry executes in system clock interrupt context.
- Do not sleep in an ISR; submit bounded deferred work.
- Repeated submissions of one work item can coalesce; it is not an event counter.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
```sh
west build -p always -b qemu_cortex_m3 projects/07_workqueue -d build/07_workqueue
west build -d build/07_workqueue -t run
```



## Expected behavior (not a captured result)
The work handler logs periodically until the timer is stopped.

## Experiment and acceptance criteria
Make the handler slower than the timer period. Explain coalescing and choose a queue/counter if every event must be preserved.

## Reference
https://docs.zephyrproject.org/4.2.0/kernel/services/threads/workqueue.html

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/07_workqueue_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

