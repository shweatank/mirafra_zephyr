# lab4_controlled_startup

Zephyr app for board `qemu_cortex_m3`. Uses `$ZEPHYR_BASE` from your environment.

    west build -p always -b qemu_cortex_m3 .
    west build -t run        # exit QEMU with Ctrl+A then X

Priority inversion variant (semaphore instead of mutex):

    west build -p always -b qemu_cortex_m3 . -- -DEXTRA_CONF_FILE=no_inherit.conf
