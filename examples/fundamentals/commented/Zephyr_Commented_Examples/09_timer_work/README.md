# A timer defers processing to a workqueue

Timer callbacks run in interrupt context. The work handler runs in a thread. The same pending work item is not a counted queue of every submit, so a separate atomic tick counter preserves batch accounting. A workqueue can be delayed by earlier handlers. Keep shared handlers short and do not assume a delayed job executes exactly at its requested delay.

Target: `qemu_cortex_m3`. Each nonblank C source line contains a purpose-specific comment.
Keep this example in its own project; do not combine all examples into one main.c.

## Build and run

Start a terminal in this example's folder after extracting the archive. The workspace
must already be initialized with the course's Zephyr v4.5.0 and SDK 1.0.1 baseline.

```sh
source ~/zephyrproject/.venv/bin/activate # Use the Python environment prepared for the course.
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr" # Identify the pinned Zephyr checkout, including for external apps.
west build -p always -d build/default -b qemu_cortex_m3 . # Configure and compile this application in a clean build directory.
west build -d build/default -t run # Start the configured QEMU target.
```

Exit QEMU with Ctrl-a, then x.

## Expected behavior

The work handler reports drained tick batches. A delayed announcement appears after it becomes eligible. A zero batch is possible after overlapping drains/submissions; account for the tick totals rather than assuming one printed line per tick.

Expected behavior is an illustration, not a captured execution result.

## Change one thing

Add controlled slow processing in the work handler. Observe tick batching and explain why the timer callback must remain short.

## Configuration comments

The comments for prj.conf and Kconfig appear immediately before their settings.
This preserves those parsers' syntax. CMake and C examples use end-of-line comments.

## Validation status

Source, comments, supporting files and command syntax were reviewed. No Zephyr
cross-compilation, QEMU execution or physical-board testing occurred here.

## References

https://docs.zephyrproject.org/latest/kernel/services/timing/timers.html
https://docs.zephyrproject.org/latest/kernel/services/threads/workqueue.html
https://docs.zephyrproject.org/latest/kernel/services/other/atomic.html
