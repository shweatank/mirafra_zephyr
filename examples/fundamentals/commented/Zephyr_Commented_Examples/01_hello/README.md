# Hello World and a sleeping main thread

This is the smallest example in the set. Sleeping releases the CPU so other ready threads can run. The print operation and scheduler add time, so this relative-delay loop is not an exact one-second sampling clock.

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

The console prints a counter and uptime roughly once per second. Uptime is in milliseconds. The 32-bit value wraps eventually.

Expected behavior is an illustration, not a captured execution result.

## Change one thing

Change 1000 to 200. Observe the increased print rate, then explain why the loop interval also includes execution time.

## Configuration comments

The comments for prj.conf and Kconfig appear immediately before their settings.
This preserves those parsers' syntax. CMake and C examples use end-of-line comments.

## Validation status

Source, comments, supporting files and command syntax were reviewed. No Zephyr
cross-compilation, QEMU execution or physical-board testing occurred here.

## References

https://docs.zephyrproject.org/latest/develop/application/index.html
https://docs.zephyrproject.org/latest/kernel/services/scheduling/index.html
