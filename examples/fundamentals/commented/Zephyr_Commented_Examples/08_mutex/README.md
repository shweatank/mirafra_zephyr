# Two threads protect a shared counter with a mutex

The mutex protects the counter invariant and has a thread owner. The completion semaphore serves a different purpose: it waits for both workers. A higher-priority waiter can trigger priority inheritance for a lower-priority mutex owner. This is a shared-state demonstration, not a measurement of inheritance timing. Mutexes are not for ISR use.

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

Both workers complete and the final counter is 200, unless a reported lock failure causes early completion.

Expected behavior is an illustration, not a captured execution result.

## Change one thing

Add a second protected variable and update both under one lock. Explain why two separate atomic counters would not automatically preserve a relation between the variables.

## Configuration comments

The comments for prj.conf and Kconfig appear immediately before their settings.
This preserves those parsers' syntax. CMake and C examples use end-of-line comments.

## Validation status

Source, comments, supporting files and command syntax were reviewed. No Zephyr
cross-compilation, QEMU execution or physical-board testing occurred here.

## References

https://docs.zephyrproject.org/latest/kernel/services/synchronization/mutexes.html
https://docs.zephyrproject.org/latest/kernel/services/synchronization/semaphores.html
