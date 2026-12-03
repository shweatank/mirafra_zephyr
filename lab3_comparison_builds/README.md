# lab3_comparison_builds

Zephyr app for board `qemu_cortex_m3`. Uses `$ZEPHYR_BASE` from your environment.

    west build -p always -b qemu_cortex_m3 .
    west build -t run        # exit QEMU with Ctrl+A then X

Or use `./build_timeslice.sh` and `./build_no_slice.sh` (pristine builds each time).
