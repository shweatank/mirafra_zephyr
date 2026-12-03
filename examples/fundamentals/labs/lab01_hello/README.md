# QEMU Hello World

Objective: QEMU Hello World. Required files are included in this folder.
Activate the Zephyr workspace virtual environment first.
Run the following from this application folder after extracting the bundle:

```sh
source ~/zephyrproject/.venv/bin/activate
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr"
west build -p always -d build/default -b qemu_cortex_m3 .
west build -d build/default -t run

```

Expected behavior (illustrative, not a captured test result): One log line per second. Exit QEMU with Ctrl-a, then x.

Troubleshooting: Check the active virtual environment, SDK ARM toolchain, and explicit build directory.


Status: authored and statically reviewed for the course. This application
was not cross-compiled, run in QEMU, or tested on physical hardware here.
Capture your local build log and runtime evidence before relying on it.
