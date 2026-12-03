#!/bin/sh
# Enable 20 ms slices with timeslice.conf (pristine build)
west build -p always -b qemu_cortex_m3 . -- \
  -DEXTRA_CONF_FILE=timeslice.conf && west build -t run
