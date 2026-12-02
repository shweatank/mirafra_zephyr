# Custom STM32F407 GPIO driver, explained simply

TechDhaba | Prashant Soni | Zephyr v4.2.0

## Slide 1: Simple code for an LED and a button

### Presenter notes

- Begin with the green LED on the board. Explain that learners will see a familiar Zephyr call reach their own GPIO implementation.
- The examples use the STM32F4 Discovery board. Code builds target Zephyr v4.2.0. A physical board run remains a learner exercise.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/README.md

## Slide 2: Start with two small examples

Example 1: LED
- Use the green LED on PD12.
- Change its state every 500 ms.

Example 2: button
- Read the user button on PA0.
- Make the LED follow a stable press.

### Presenter notes

- Ask learners to identify the green LED and blue user button before opening the source. The button example polls the input and filters short changes in software.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts
- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/samples/blink/src/main.c
- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/samples/button_led/src/main.c

## Slide 3: What we will learn

### Presenter notes

- Keep the hardware operation and the Zephyr integration separate in the explanation. Return to the LED example whenever a new concept feels abstract.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/README.md

## Slide 4: The board pins we will use

Board item | STM32F407 pin | Direction
Green LED, led0 | PD12 | Output
User button, sw0 | PA0 | Input
Other LEDs | PD13 to PD15 | Output, later exercise

### Presenter notes

- The board aliases already identify the LED and button. The overlay changes which driver owns the GPIO controllers while preserving those aliases.
- No external LED or button wiring is needed for these two examples.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 5: Output drives a level, input reads a level

### Presenter notes

- An output is a signal the program drives. An input is a signal the program observes. The on-board LED and button use active-high definitions in this board configuration.

### Sources

- https://www.st.com/resource/en/reference_manual/rm0090-stm32f407-advanced-armbased-32bit-mcus-stmicroelectronics.pdf
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 6: A register is a hardware control value

Register | Offset | Simple meaning
MODER | 0x00 | Choose input or output.
OTYPER | 0x04 | Choose output type.
OSPEEDR | 0x08 | Choose output edge speed.
PUPDR | 0x0c | Choose an internal pull resistor.
IDR | 0x10 | Read the pin level.
ODR | 0x14 | Read the output latch.
BSRR | 0x18 | Set or clear selected output bits.

### Presenter notes

- An offset is the register position relative to a GPIO port base address. GPIOA begins at 0x40020000 and GPIOD at 0x40020c00 on this SoC.
- The core uses 32-bit MMIO accesses. Only the selected pin fields change.
- OSPEEDR controls output edge characteristics, not the LED blink interval.

### Sources

- https://www.st.com/resource/en/reference_manual/rm0090-stm32f407-advanced-armbased-32bit-mcus-stmicroelectronics.pdf

## Slide 7: MODER gives each pin two mode bits

For PD12, use bits 25 and 24

Bit pair | Mode | Use in this lesson
00 | Input | Read the PA0 button.
01 | Output | Drive the PD12 LED.
10 | Alternate function | A peripheral controls the pin.
11 | Analog | Disconnect the digital GPIO mode.

### Presenter notes

- Two bits encode four choices. Pin n starts at bit 2*n, so pin 12 starts at bit 24. The app configures the pin once before changing its value.

### Sources

- https://www.st.com/resource/en/reference_manual/rm0090-stm32f407-advanced-armbased-32bit-mcus-stmicroelectronics.pdf

## Slide 8: Enable the GPIO clock first

Zephyr supplies the shared clock controller

```
return clock_control_on(
    cfg->clock,
    (clock_control_subsys_t)&cfg->gate);
```

Complete source: `drivers/gpio_td_stm32f407.c`

### Presenter notes

- The driver enables the GPIO clock during device initialization. It does not reset the entire port, because that could disturb unrelated pins.
- Clock control remains a Zephyr platform service. GPIO mode and data access use the custom register core.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/gpio_td_stm32f407.c

## Slide 9: Change only the selected mode bits

Keep the settings of neighboring pins

```
uint32_t shift = 2u * pin;
uint32_t field = 3u << shift;

replace_bits(io, TD_MODER, field,
             (uint32_t)mode << shift);
```

Complete source: `drivers/td_gpio_hw.c`

### Presenter notes

- Walk through the excerpt from top to bottom. The complete source includes argument and error checks.

### Sources

- https://www.st.com/resource/en/reference_manual/rm0090-stm32f407-advanced-armbased-32bit-mcus-stmicroelectronics.pdf
- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/td_gpio_hw.c

## Slide 10: Load the starting value before output mode

### Presenter notes

- Preloading the latch avoids enabling the pin with a stale latch value. This sequence improves startup behavior but is not an electrical glitch certification.
- GPIO_OUTPUT_INACTIVE reaches the driver as the correct physical initial value after Zephyr handles active-low logic.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/td_gpio_hw.c
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/gpio.h

## Slide 11: BSRR sets and clears PD12

Operation | Write this BSRR bit | Value
Set PD12 high | Bit 12 | 0x00001000
Clear PD12 low | Bit 28, which is 12 + 16 | 0x10000000

### Presenter notes

- BSRR has separate set and reset halves. Writing zero in an unselected position leaves that output unchanged.
- The core constructs disjoint set/reset masks, so it never asks BSRR to set and clear the same pin together.

### Sources

- https://www.st.com/resource/en/reference_manual/rm0090-stm32f407-advanced-armbased-32bit-mcus-stmicroelectronics.pdf

## Slide 12: Use one BSRR write for a masked change

The mask selects which pins may change

```
uint32_t set = mask & value;
uint32_t reset = mask & (uint16_t)~value;

io->write(io->context, TD_BSRR,
          set | (reset << 16));
```

Complete source: `drivers/td_gpio_hw.c`

### Presenter notes

- Walk through the excerpt from top to bottom. The complete source includes argument and error checks.

### Sources

- https://www.st.com/resource/en/reference_manual/rm0090-stm32f407-advanced-armbased-32bit-mcus-stmicroelectronics.pdf
- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/td_gpio_hw.c

## Slide 13: Toggle needs a protected sequence

The operation
- Read the output latch in ODR.
- Write the opposite selected value through BSRR.

The lock
- A spinlock protects this sequence.
- Driver writers share the same lock.

### Presenter notes

- A BSRR write is one hardware update. Toggling still needs a read followed by a write, so the wrapper serializes the complete sequence.
- This lock coordinates calls through this driver. Unrelated direct register writers do not share it and must not alter the owned pins concurrently.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/gpio_td_stm32f407.c
- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/td_gpio_hw.c

## Slide 14: Read the button through IDR

IDR contains the observed pin levels

```
uint16_t td_gpio_hw_read(
    const struct td_gpio_io *io)
{
    return (uint16_t)io->read(
        io->context, TD_IDR);
}
```

Complete source: `drivers/td_gpio_hw.c`

### Presenter notes

- Walk through the excerpt from top to bottom. The complete source includes argument and error checks.

### Sources

- https://www.st.com/resource/en/reference_manual/rm0090-stm32f407-advanced-armbased-32bit-mcus-stmicroelectronics.pdf
- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/td_gpio_hw.c

## Slide 15: Familiar calls reach our custom driver

Application call | Custom backend
gpio_pin_configure_dt() | td_pin_configure()
gpio_pin_set_dt() | td_set_bits() or td_clear_bits()
gpio_pin_toggle_dt() | td_toggle_bits()
gpio_pin_get_dt() | td_port_get_raw()

### Presenter notes

- The app keeps the standard Zephyr GPIO API. The compatible string selects our new backend instead of the stock STM32 GPIO implementation.
- The raw backend uses physical levels. Zephyr uses the common invert mask to implement logical active-low operations.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/gpio.h
- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/gpio_td_stm32f407.c

## Slide 16: Keep fixed settings and live state separate

Each controller has its own configuration and data

```
struct td_gpio_config {
    struct gpio_driver_config common;
    uintptr_t base;
    /* Clock fields follow. */
};

struct td_gpio_data {
    struct gpio_driver_data common;
    /* Lock and live state follow. */
};
```

Complete source: `drivers/gpio_td_stm32f407.c`

### Presenter notes

- Walk through the excerpt from top to bottom. The complete source includes argument and error checks.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/gpio_td_stm32f407.c

## Slide 17: The binding names our controller

The compatible string joins Devicetree and C

```
compatible: "techdhaba,stm32f407-gpio"

properties:
  reg:
    required: true
  clocks:
    required: true
```

Complete source: `dts/bindings/gpio/techdhaba,stm32f407-gpio.yaml`

### Presenter notes

- The full binding includes gpio-controller.yaml and base.yaml. It blocks the generic ngpios default before declaring the F407 value of 16.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/dts/bindings/gpio/techdhaba,stm32f407-gpio.yaml

## Slide 18: The overlay selects the custom driver

This excerpt changes ownership of GPIOD

```
&gpiod {
    compatible =
        "techdhaba,stm32f407-gpio";
    ngpios = <16>;
    gpio-reserved-ranges = <0 12>;
    status = "okay";
};
```

Complete source: `samples/blink/boards/stm32f4_disco.overlay`

### Presenter notes

- The same overlay changes GPIOA and permits only PA0 there. Board led0 and sw0 aliases continue to refer to those controllers.
- The sample configuration disables the stock GPIO and EXTI drivers. One backend owns each replaced controller.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/samples/blink/boards/stm32f4_disco.overlay

## Slide 19: Add the driver as a Zephyr module

The sample finds this module before loading Zephyr

```
list(APPEND ZEPHYR_EXTRA_MODULES
     ${TD_GPIO_MODULE})

find_package(Zephyr REQUIRED
             HINTS $ENV{ZEPHYR_BASE})
```

Complete source: `samples/blink/CMakeLists.txt`

### Presenter notes

- The complete sample computes TD_GPIO_MODULE as the module directory. The root CMake file selects the two driver source files when CONFIG_TD_GPIO_STM32F407 is enabled.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/zephyr/module.yml
- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/CMakeLists.txt
- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/samples/blink/CMakeLists.txt

## Slide 20: Initialization prepares register access

The base address belongs to the device configuration

```
data->io = (struct td_gpio_io){
    mmio_read,
    mmio_write,
    (void *)cfg
};

return clock_control_on(cfg->clock,
    (clock_control_subsys_t)&cfg->gate);
```

Complete source: `drivers/gpio_td_stm32f407.c`

### Presenter notes

- Initialization runs at PRE_KERNEL_1 priority 45 in the validated build. This is an initialization order, not a scheduler priority.
- The wrapper checks clock-device readiness before this excerpt. Native tests replace the MMIO callbacks with a register model.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/gpio_td_stm32f407.c

## Slide 21: Configure a pin through the core

The lock protects register field updates

```
k_spinlock_key_t key =
    k_spin_lock(&data->lock);

int rc = td_gpio_hw_configure(
    &data->io, pin, mode, pull, initial);

k_spin_unlock(&data->lock, key);
```

Complete source: `drivers/gpio_td_stm32f407.c`

### Presenter notes

- The complete function translates Zephyr input/output/pull flags into the small core enums. It tracks which pins the caller configured as outputs.
- Pin configuration and logical active-low changes should be done during setup, rather than concurrently from multiple threads.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/gpio_td_stm32f407.c

## Slide 22: Write only configured output pins

The wrapper checks the allowed mask and direction

```
if (pins & ~data->outputs) {
    rc = -EACCES;
} else {
    td_gpio_hw_write(
        &data->io, pins, value);
}
```

Complete source: `drivers/gpio_td_stm32f407.c`

### Presenter notes

- This is the write branch from change_outputs. The complete code checks the Devicetree mask, takes the lock and handles toggling separately.
- The real function casts the validated 16-bit masks explicitly. Zero-mask writes leave hardware unchanged.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/gpio_td_stm32f407.c

## Slide 23: Return the selected raw input levels

Zephyr handles logical polarity above this layer

```
*value = td_gpio_hw_read(&data->io)
       & cfg->common.port_pin_mask;

return 0;
```

Complete source: `drivers/gpio_td_stm32f407.c`

### Presenter notes

- Raw reads report physical levels. gpio_pin_get_dt selects the requested bit and applies active-low logic if the board definition requests it.
- The complete function rejects a null output pointer before this excerpt.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/gpio_td_stm32f407.c

## Slide 24: Register the device with Zephyr

One declaration creates each enabled port instance

```
DEVICE_DT_INST_DEFINE(
    n, td_gpio_init, NULL,
    &td_data_##n, &td_config_##n,
    PRE_KERNEL_1,
    CONFIG_TD_GPIO_INIT_PRIORITY,
    &td_gpio_api);
```

Complete source: `drivers/gpio_td_stm32f407.c`

### Presenter notes

- This excerpt lives inside the TD_GPIO_DEFINE(n) macro, where token pasting creates unique data/config symbols. It is not a standalone function call.
- DT_INST_FOREACH_STATUS_OKAY expands the macro for the enabled custom-compatible ports.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/gpio_td_stm32f407.c

## Slide 25: Example 1: blink the green LED

The complete app also checks readiness and errors

```
gpio_pin_configure_dt(
    &led, GPIO_OUTPUT_INACTIVE);

for (;;) {
    gpio_pin_toggle_dt(&led);
    k_msleep(500);
}
```

Complete source: `samples/blink/src/main.c`

### Presenter notes

- The on/off state changes every 500 ms, giving a complete cycle of about one second plus scheduling overhead.
- k_msleep blocks the main thread and lets the scheduler run other work. This app does not need a separate worker thread.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/samples/blink/src/main.c

## Slide 26: Example 2: read the user button

The complete app filters short contact changes

```
gpio_pin_configure_dt(
    &button, GPIO_INPUT | GPIO_PULL_DOWN);

int value = gpio_pin_get_dt(&button);

/* After three equal observations: */
gpio_pin_set_dt(&led, stable);
```

Complete source: `samples/button_led/src/main.c`

### Presenter notes

- The full example samples about every 10 ms. A changed candidate begins at count 1; two more matching observations accept it.
- The LED follows the accepted button level. This uses polling and does not register an interrupt callback.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/samples/button_led/src/main.c

## Slide 27: Accept three equal button observations

Illustrative samples about 10 ms apart

Sample | Observed value | What the app does
1 | 1 | New candidate, count 1.
2 | 0 | Candidate changes, count 1.
3 | 1 | Candidate changes, count 1.
4 | 1 | Count becomes 2.
5 | 1 | Count becomes 3, accept pressed.

### Presenter notes

- These values illustrate contact bounce, not measured board data. The filter counts repeated observations rather than proving a continuous stable duration.
- Three samples span about 20 ms between the first and third observation, with extra scheduling/arrival latency. Avoid describing this as an exact 30 ms delay.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/samples/button_led/src/main.c

## Slide 28: Build and flash the blink example

Run from the initialized Zephyr workspace

```
export TD_GPIO="/absolute/path/to/stm32f407_gpio"

west build -p always -b stm32f4_disco \
  "$TD_GPIO/samples/blink" -d build/td-gpio

west flash -d build/td-gpio
```

Complete source: `docs/QUICK_START.md`

### Presenter notes

- The full quick-start guide covers module placement and toolchain selection. Native simulator builds use a different host toolchain.
- No UART terminal is required. These apps use the on-board LED and button, with serial/console disabled.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/docs/QUICK_START.md

## Slide 29: Check the visible board behavior

Application | Expected observation
samples/blink | The green LED changes state about every 500 ms.
samples/button_led | The LED follows the accepted press and release.
If it fails | Inspect td_gpio_error in the matching GDB build.

### Presenter notes

- These observations are acceptance criteria for the board run. The package does not claim a completed physical-board test.
- No console messages appear because the sample configuration disables serial and console output.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/samples/blink/src/main.c
- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/samples/button_led/src/main.c

## Slide 30: Use tests and board checks together

Native tests
- Check set/reset values and neighboring pins.
- Check input reads and configuration order.

Board checks
- Confirm the actual LED and button response.
- Check voltage, wiring and timing when needed.

### Presenter notes

- The native suite executes the production register core through a small modeled register bank. It does not execute the STM32 MMIO or wrapper on a real MCU.
- Read VALIDATION.md for recorded build/test results and remaining checks.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/tests/core/src/main.c
- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/VALIDATION.md

## Slide 31: Debug with one error variable

Use the exact ELF from the flashed application

```
west debug -d build/td-gpio

# In GDB after connecting:
break td_gpio_init
break td_pin_configure
print td_gpio_error
```

Complete source: `docs/QUICK_START.md`

### Presenter notes

- Set initialization breakpoints before reset/continue if init already completed. A matching ST-Link/debug server and Arm GDB are required.
- Inspect MODER, IDR and ODR for the relevant port. BSRR is a write-action register, so an ordinary stored readback is not a useful output-state test.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/docs/QUICK_START.md

## Slide 32: Three quick questions

- Which register selects input or output mode?
- Which register reads the button level?
- Which register sets or clears one output bit?

### Presenter notes

- Pause and let learners answer before moving to the next slide. Ask them to find the corresponding constants in td_gpio_hw.h.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/td_gpio_hw.h

## Slide 33: Answers to the quick questions

Question | Answer
Choose the mode | MODER
Read the button level | IDR
Set or clear an output bit | BSRR

### Presenter notes

- Finish by tracing one gpio_pin_set_dt call to the BSRR write in the custom core. Learners should be able to explain both the app call and the register action.

### Sources

- https://www.st.com/resource/en/reference_manual/rm0090-stm32f407-advanced-armbased-32bit-mcus-stmicroelectronics.pdf
- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/drivers/td_gpio_hw.c

## Slide 34: Open the source and try one change

### Presenter notes

- Changing the LED alias chooses another on-board LED on PD13..PD15, which the supplied mask allows. No register addresses should need changing in main().
- Design reference: TechDhaba Day 8 deck. This deck reuses its dark palette and type hierarchy, while all GPIO content is new.

### Sources

- https://github.com/shweatank/mirafra_zephyr/blob/main/examples/custom-drivers/stm32f407_gpio/README.md
- https://chatgpt.com/space/page_ee92fe39904081918bff798db78dbc3c
