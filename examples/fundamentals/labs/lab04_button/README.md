# Button ISR to thread

Objective: Button ISR to thread. Required files are included in this folder.
Activate the Zephyr workspace virtual environment first.
Run the following from this application folder after extracting the bundle:

```sh
source ~/zephyrproject/.venv/bin/activate
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr"
west build -p always -d build/default -b stm32f4_disco/stm32f407xx .
west flash -d build/default -r openocd

```

Expected behavior (illustrative, not a captured test result): Press USER. The thread prints drained edge counts. Bounce can create more than one edge.

Troubleshooting: The binary semaphore signals work availability. The atomic counter preserves the count until drained. Debounce is an extension exercise.


Status: authored and statically reviewed for the course. This application
was not cross-compiled, run in QEMU, or tested on physical hardware here.
Capture your local build log and runtime evidence before relying on it.
