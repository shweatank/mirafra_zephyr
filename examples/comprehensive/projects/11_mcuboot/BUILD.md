# Sysbuild command
```sh
west build -p always --sysbuild -b nrf52840dk/nrf52840 projects/11_mcuboot -d build/11_mcuboot
west flash -d build/11_mcuboot
```
Check build/11_mcuboot/domains.yaml and each image .config. The board must expose correct boot/slot partitions. Never assume FRDM-RW612 has the same flash layout or runner.
