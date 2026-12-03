# MCUboot, signed images and test updates

## Objective
Build a bootloader/application pair and distinguish boot verification from image transport.

## Target and prerequisites
MCUboot hardware. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- Sysbuild manages MCUboot and the application as separate images.
- A test update requires pending state, successful boot and confirmation to avoid rollback.
- Factory flashing is not an OTA transport; production signing keys must be managed separately.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
```sh
west build -p always --sysbuild -b nrf52840dk/nrf52840 projects/11_mcuboot -d build/11_mcuboot
west flash -d build/11_mcuboot
```

Use the sysbuild command in BUILD.md instead of the generic command above. The starter confirms its running image; an actual update additionally needs a configured upload transport, secondary-slot write, pending request and reset. Do not claim image swapping was tested by a factory flash.

## Expected behavior (not a captured result)
MCUboot boots a signed application; the application reports the confirmation return code.

## Experiment and acceptance criteria
Follow UPDATE_EXPERIMENT.md to stage an image via upstream SMP server. Demonstrate test, confirm and rollback separately. Use development keys only for this workshop.

## Reference
https://docs.zephyrproject.org/4.2.0/build/sysbuild/index.html
