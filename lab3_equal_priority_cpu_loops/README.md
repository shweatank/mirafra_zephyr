# lab3_equal_priority_cpu_loops

Zephyr app for board `qemu_cortex_m3`. Uses `$ZEPHYR_BASE` from your environment.

    west build -p always -b qemu_cortex_m3 .
    west build -t run        # exit QEMU with Ctrl+A then X

Compare:

    west build -p always -b qemu_cortex_m3 . -- -DEXTRA_CONF_FILE=timeslice.conf
    west build -p always -b qemu_cortex_m3 . -- -DEXTRA_CONF_FILE=no_slice.conf
