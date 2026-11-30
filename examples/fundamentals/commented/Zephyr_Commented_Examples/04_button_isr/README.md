# Button interrupt signaling a thread

The binary semaphore signals that work may exist. The atomic counter preserves the edge count until the thread drains it. Mechanical bounce can produce several edges per press. A later wakeup can occasionally drain zero edges if an earlier drain already included that edge; this does not lose the counted event.

Target: `stm32f4_disco/stm32f407xx`. Each nonblank C source line contains a purpose-specific comment.
Keep this example in its own project; do not combine all examples into one main.c.

## Build and run

Start a terminal in this example's folder after extracting the archive. The workspace
must already be initialized with the course's Zephyr v4.5.0 and SDK 1.0.1 baseline.

```sh
source ~/zephyrproject/.venv/bin/activate # Use the Python environment prepared for the course.
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr" # Identify the pinned Zephyr checkout, including for external apps.
west build -p always -d build/default -b stm32f4_disco/stm32f407xx . # Configure and compile this application in a clean build directory.
west flash -d build/default -r openocd # Program the STM32 through the selected OpenOCD runner.
```

For console output, connect a 3.3 V USB-to-UART adapter to USART2: PA2 TX to adapter RX, PA3 RX to adapter TX, and common ground. Use 115200 8N1. Programming USB and console wiring are separate paths.

## Expected behavior

Press USER. The consumer prints batches of observed edges. One physical press may produce multiple edges.

Expected behavior is an illustration, not a captured execution result.

## Change one thing

Add debounce using delayed work. Decide whether you want a stable press event or a count of every electrical edge.

## Configuration comments

The comments for prj.conf and Kconfig appear immediately before their settings.
This preserves those parsers' syntax. CMake and C examples use end-of-line comments.

## Validation status

Source, comments, supporting files and command syntax were reviewed. No Zephyr
cross-compilation, QEMU execution or physical-board testing occurred here.

## References

https://docs.zephyrproject.org/latest/hardware/peripherals/gpio.html
https://docs.zephyrproject.org/latest/kernel/services/interrupts.html
https://docs.zephyrproject.org/latest/kernel/services/other/atomic.html
https://docs.zephyrproject.org/latest/kernel/services/synchronization/semaphores.html
