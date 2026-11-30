# A repeatable read-and-reset race and its atomic fix

The producer is a thread so the problematic ordering can be forced without interrupt injection. It models the same read-between-reset event loss that an ISR can cause. Semaphore handshakes make the demonstration repeatable. An aligned individual access being atomic does not make two accesses one transaction.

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

Default fixed mode: pending=1, remaining=1, total=2. Broken mode: pending=1, remaining=0, total=1. These are expected illustrations.

Expected behavior is an illustration, not a captured execution result.

## Change one thing

Build broken mode with the provided broken.conf, then explain exactly which write erases the second event.

## Configuration comments

The comments for prj.conf and Kconfig appear immediately before their settings.
This preserves those parsers' syntax. CMake and C examples use end-of-line comments.

## Validation status

Source, comments, supporting files and command syntax were reviewed. No Zephyr
cross-compilation, QEMU execution or physical-board testing occurred here.

## References

https://docs.zephyrproject.org/latest/kernel/services/other/atomic.html
https://docs.zephyrproject.org/latest/kernel/services/synchronization/semaphores.html

## Deliberately broken variant

```sh
west build -p always -d build/broken -b qemu_cortex_m3 . -- -DEXTRA_CONF_FILE=broken.conf # Build the deliberate read/reset bug.
west build -d build/broken -t run # Observe the missing event in the broken variant.
```
