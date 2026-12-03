# lab2_observer_timing

Zephyr app for board `qemu_cortex_m3`. Uses `$ZEPHYR_BASE` from your environment.

    west build -p always -b qemu_cortex_m3 .
    west build -t run        # exit QEMU with Ctrl+A then X

Variant (worker priority 3, observer can preempt it):

    west build -p always -b qemu_cortex_m3 . -- -DEXTRA_CONF_FILE=worker_prio3.conf
