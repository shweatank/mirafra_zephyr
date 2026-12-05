# Signed-image workflow (requires MCUboot module and Arm toolchain)
From an initialized Zephyr v4.2.0 workspace, use the STM32F407 Discovery target:

```sh
west build --sysbuild -p always -b stm32f4_disco /absolute/path/to/this/app -d build/update-lab
west flash -d build/update-lab
```

Inspect `build/update-lab/domains.yaml`, each image .config, the resolved flash layout,
and the signed application artifact before running. Obtain MCUboot through the
Zephyr v4.2.0 west manifest. Follow the release's MCUboot sample and board layout.
The default MCUboot development key is for a disposable lab. Create private keys
outside this repository for an explicit signing experiment.

This app demonstrates the health/confirmation boundary. Staging a second image,
test-pending state and rollback require the board-compatible update mode and
transport for this target. Changing healthy=false
only skips confirmation. It does not, by itself, stage an update or cause rollback.

STM32F407 has nonuniform flash sectors. This lab places both 384 KiB slots on
128 KiB sector boundaries and provides a 128 KiB scratch area. The bootloader
occupies the first 128 KiB. Confirm the exact MCU has 1 MiB flash before use.
The app overlay selects slot0, and sysbuild/mcuboot.overlay selects boot_partition.
Inspect both resolved DTS files and check that the images fit before flashing.

For a trial upgrade, use a separately configured compatible upload transport or
debug-probe procedure to place the signed second image in slot1 without erasing
slot0 or the bootloader, mark the test upgrade, reset, and observe MCUboot. Test
confirmation and skipped-confirmation recovery separately. This course provides
the signed boot/application build and confirmation boundary, not a claimed tested
OTA transport. Never write an arbitrary raw image to a slot without its matching
signed header/trailer format and update-state procedure.
