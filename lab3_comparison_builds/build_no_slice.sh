#!/bin/sh
# no_slice.conf contains CONFIG_TIMESLICING=n (pristine build)
west build -p always -b qemu_cortex_m3 . -- \
  -DEXTRA_CONF_FILE=no_slice.conf && west build -t run
