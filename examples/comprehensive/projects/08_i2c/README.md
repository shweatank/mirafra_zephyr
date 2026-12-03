# I2C device access and error handling

## Objective
Read a TMP102-compatible temperature sensor at address 0x48.

## Target and prerequisites
Hardware + sensor. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- Use a devicetree binding and alias for a real bus device.
- Check controller readiness and every transfer result.
- The conversion here assumes TMP102 normal 12-bit mode, not extended mode.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
```sh
west build -p always -b nrf52840dk/nrf52840 projects/08_i2c -d build/08_i2c
west flash -d build/08_i2c
```

Copy app.overlay.example to app.overlay only after checking the bus label, pinctrl and wiring. On the nRF52840 DK default Arduino I2C pins are board-defined; verify zephyr.dts. Use 3.3 V-compatible wiring and pull-ups. Connect ADD0 for 0x48. Do not assume STM32 or RW612 uses the same pins.

## Expected behavior (not a captured result)
A temperature in milli-degrees C or an explicit transfer error; no fabricated success output.

## Experiment and acceptance criteria
Disconnect sensor, record error, restore sensor, and demonstrate recovery. Check positive and negative conversion vectors.

## Reference
https://docs.zephyrproject.org/4.2.0/hardware/peripherals/i2c.html
