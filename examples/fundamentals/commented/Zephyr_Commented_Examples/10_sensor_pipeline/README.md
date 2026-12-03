# Integrated periodic acquisition, message queue and heartbeat

The default source is simulated and can run on QEMU. The same code can be built for STM32F407, where it uses led0 when ready. The startup gate prevents workers from touching resources before main finishes setup. A binary sampling semaphore merges overdue releases, while the atomic dropped counter counts failed queue insertions only. These are different loss mechanisms. No hard deadline guarantee is implied by the example priorities or timeouts.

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

Readings appear about every 100 ms, and heartbeat logs appear about every second. Real timing depends on configuration and workload. STM32 additionally toggles the optional LED.

Expected behavior is an illustration, not a captured execution result.

## Change one thing

Replace only the simulated acquisition with the checked I2C read from example 06. Define the read-error policy and account for controller transfer timeout separately from the queue timeout.

## Configuration comments

The comments for prj.conf and Kconfig appear immediately before their settings.
This preserves those parsers' syntax. CMake and C examples use end-of-line comments.

## Validation status

Source, comments, supporting files and command syntax were reviewed. No Zephyr
cross-compilation, QEMU execution or physical-board testing occurred here.

## References

https://docs.zephyrproject.org/latest/kernel/services/timing/timers.html
https://docs.zephyrproject.org/latest/kernel/services/data_passing/message_queues.html
https://docs.zephyrproject.org/latest/services/logging/index.html

## Optional STM32 build

```sh
west build -p always -d build/stm32 -b stm32f4_disco/stm32f407xx . # Build the same simulation with optional board LED support.
west flash -d build/stm32 -r openocd # Program this STM32 build through the selected runner.
```
