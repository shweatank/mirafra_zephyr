# Deterministic race diagnosis

Objective: Deterministic race diagnosis. Required files are included in this folder.
Activate the Zephyr workspace virtual environment first.
Run the following from this application folder after extracting the bundle:

```sh
source ~/zephyrproject/.venv/bin/activate
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr"
west build -p always -d build/default -b qemu_cortex_m3 .
west build -d build/default -t run

```

Expected behavior (illustrative, not a captured test result): Fixed mode reports pending=1, remaining=1, total=2. Broken mode reports total=1.

Troubleshooting: The worker is a thread that models an asynchronous event producer. Semaphore handshakes force the interleaving. This is not an on-board interrupt test.


## Broken mode

```sh
west build -p always -d build/broken -b qemu_cortex_m3 . -- -DEXTRA_CONF_FILE=broken.conf
west build -d build/broken -t run
```

Status: authored and statically reviewed for the course. This application
was not cross-compiled, run in QEMU, or tested on physical hardware here.
Capture your local build log and runtime evidence before relying on it.
