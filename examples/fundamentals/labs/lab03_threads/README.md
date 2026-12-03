# Thread priorities

Objective: Thread priorities. Required files are included in this folder.
Activate the Zephyr workspace virtual environment first.
Run the following from this application folder after extracting the bundle:

```sh
source ~/zephyrproject/.venv/bin/activate
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr"
west build -p always -d build/default -b qemu_cortex_m3 .
west build -d build/default -t run

```

Expected behavior (illustrative, not a captured test result): A wakes about every 250 ms and B about every second. Console timing is approximate.

Troubleshooting: A has priority 2 and B priority 5. Sleeping releases the CPU. Logging perturbs timing.


Status: authored and statically reviewed for the course. This application
was not cross-compiled, run in QEMU, or tested on physical hardware here.
Capture your local build log and runtime evidence before relying on it.
