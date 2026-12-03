# Producer and consumer with a bounded message queue

A message queue copies the structure bytes. The producer can reuse its local item after a successful put. Pointer members would still require a separate lifetime rule. Extra queue depth can absorb a burst but does not fix a permanently slower consumer.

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

Queue age increases and puts eventually fail because the consumer sleeps 150 ms while production happens about every 100 ms.

Expected behavior is an illustration, not a captured execution result.

## Change one thing

Change the consumer sleep to 50 ms. Compare sample age and drop behavior without changing queue depth.

## Configuration comments

The comments for prj.conf and Kconfig appear immediately before their settings.
This preserves those parsers' syntax. CMake and C examples use end-of-line comments.

## Validation status

Source, comments, supporting files and command syntax were reviewed. No Zephyr
cross-compilation, QEMU execution or physical-board testing occurred here.

## References

https://docs.zephyrproject.org/latest/kernel/services/data_passing/message_queues.html
https://docs.zephyrproject.org/latest/kernel/services/scheduling/index.html
