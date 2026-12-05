# Simple custom STM32F407 GPIO driver

**TechDhaba — Prashant Soni — Zephyr v4.2.0**

Start with two small examples:

1. Blink the board's green LED on **PD12**.
2. Read the user button on **PA0** and make the LED follow it.

The application uses normal Zephyr GPIO calls. This module supplies a new GPIO
driver underneath those calls. Its own C code reads and writes the GPIO
registers directly. Zephyr supplies clock control, device registration and a
short lock around shared register operations.

## Start here

Read [docs/QUICK_START.md](docs/QUICK_START.md), then open
[samples/blink/src/main.c](samples/blink/src/main.c).

From an initialized Zephyr v4.2.0 workspace with an Arm toolchain:

```sh
export TD_GPIO="/absolute/path/to/stm32f407_gpio"
west build -p always -b stm32f4_disco "$TD_GPIO/samples/blink" -d build/td-gpio
west flash -d build/td-gpio
```

Use `samples/button_led` instead of `samples/blink` for the second example.
Both examples use the on-board LED/button. No external GPIO wiring or serial
terminal is required.

## Four calls to understand

| Application call | Meaning |
| --- | --- |
| `gpio_pin_configure_dt()` | Choose input or output and its starting state. |
| `gpio_pin_set_dt()` | Set the logical output value. |
| `gpio_pin_toggle_dt()` | Change the output to its opposite value. |
| `gpio_pin_get_dt()` | Read the logical input value. |

## Important files

| File | What it teaches |
| --- | --- |
| [drivers/gpio_td_stm32f407.c](drivers/gpio_td_stm32f407.c) | Connect the custom hardware code to the Zephyr GPIO API. |
| [drivers/td_gpio_hw.c](drivers/td_gpio_hw.c) | Configure one pin, read IDR and write BSRR. |
| [drivers/td_gpio_hw.h](drivers/td_gpio_hw.h) | Register offsets and small mode definitions. |
| [samples/blink/boards/stm32f4_disco.overlay](samples/blink/boards/stm32f4_disco.overlay) | Choose the new driver and reserve other pins. |
| [samples/blink/src/main.c](samples/blink/src/main.c) | Blink the green LED. |
| [samples/button_led/src/main.c](samples/button_led/src/main.c) | Poll the button with a small software filter. |
| [SLIDE_CODE_MAP.csv](SLIDE_CODE_MAP.csv) | Find the full file for each code/command slide. |
| [VALIDATION.md](VALIDATION.md) | See the completed checks and remaining board tests. |

The module has its own binding, Kconfig and CMake files. The samples add it
automatically through `ZEPHYR_EXTRA_MODULES`.

## Presentation

- [34-slide editable PowerPoint](https://github.com/shweatank/mirafra_zephyr/blob/main/presentations/custom-drivers/TechDhaba_STM32F407_Custom_GPIO_Simple.pptx)
- [Slide notes](https://github.com/shweatank/mirafra_zephyr/blob/main/notes/custom-drivers/TechDhaba_STM32F407_Custom_GPIO_Slide_Notes.md)
- [Editable presentation](https://chatgpt.com/space/page_c5816d7c5ca08191ad5617408590aaf2)

The complete ZIP also contains the PowerPoint and notes for offline use.

## Small, deliberate scope

The driver supports digital input, push-pull output, pull-up/down selection,
masked output writes and toggle. It selects low output edge speed. The button
example uses polling. Interrupts, open-drain output and power-management
transitions are outside this small teaching implementation.

The supplied overlay permits **PA0** and **PD12–PD15**. Configure a pin as output
before writing it. Keep other direct register writers away from these pins and
finish configuration before concurrent use. Some unsupported pin requests can
trigger Zephyr API assertions before reaching this driver's checks.

Both applications compile for `stm32f4_disco`, and all 12 native register-core
tests pass. Physical-board behavior remains to be checked.

Code license: [Apache-2.0](LICENSE).
