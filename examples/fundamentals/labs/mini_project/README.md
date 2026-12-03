# Sensor pipeline

Objective: Sensor pipeline. Required files are included in this folder.
Activate the Zephyr workspace virtual environment first.
Run the following from this application folder after extracting the bundle:

```sh
source ~/zephyrproject/.venv/bin/activate
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr"
west build -p always -d build/default -b qemu_cortex_m3 .
west build -d build/default -t run

```

Expected behavior (illustrative, not a captured test result): Simulated readings arrive about every 100 ms. Heartbeat logs every second. A board build also uses led0 when available.

Troubleshooting: Workers wait on start_gate until main configures the optional LED. The timer callback only signals a semaphore. No hard real-time guarantee is asserted.


Status: authored and statically reviewed for the course. This application
was not cross-compiled, run in QEMU, or tested on physical hardware here.
Capture your local build log and runtime evidence before relying on it.
