# Devicetree, Kconfig and GPIO

## Objective
Drive the board LED using a devicetree alias rather than a hardcoded register.

## Target and prerequisites
Hardware. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- Devicetree describes hardware; Kconfig selects software features.
- DT_ALIAS(led0) resolves the selected board LED.
- GPIO_DT_SPEC_GET carries controller, pin and polarity flags.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
```sh
west build -p always -b nrf52840dk/nrf52840 projects/02_gpio_dts -d build/02_gpio_dts
west flash -d build/02_gpio_dts
```

Inspect build/02_gpio_dts/zephyr/zephyr.dts and .config. On STM32F407 Discovery, select stm32f4_disco and verify led0 exists. No custom LED wiring is assumed.

## Expected behavior (not a captured result)
The onboard led0 toggles every half second.

## Experiment and acceptance criteria
Change only the period, rebuild, then explain which generated file contains GPIO mapping and which contains CONFIG_GPIO.

## Reference
https://docs.zephyrproject.org/4.2.0/build/dts/index.html
