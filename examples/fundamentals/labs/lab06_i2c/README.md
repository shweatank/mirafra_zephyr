# TMP117 external sensor

Objective: TMP117 external sensor. Required files are included in this folder.
Activate the Zephyr workspace virtual environment first.
Run the following from this application folder after extracting the bundle:

```sh
source ~/zephyrproject/.venv/bin/activate
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr"
west build -p always -d build/default -b stm32f4_disco/stm32f407xx .
west flash -d build/default -r openocd

```

Expected behavior (illustrative, not a captured test result): Print temperature_mC every second or report a negative transfer error.

Troubleshooting: Requires a TMP117 breakout configured for address 0x48. Connect 3.3 V, common ground, PB6 SCL and PB9 SDA. Ensure pull-ups to 3.3 V. Controller readiness does not prove sensor presence.


Status: authored and statically reviewed for the course. This application
was not cross-compiled, run in QEMU, or tested on physical hardware here.
Capture your local build log and runtime evidence before relying on it.
