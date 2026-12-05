# Quick start

## 1. Get the tools ready

Use an **STM32F4 Discovery board with STM32F407VG**, an initialized **Zephyr
v4.2.0** workspace, an Arm toolchain and ST-Link/OpenOCD host support.

For a new workspace, follow the official host prerequisites first:
https://docs.zephyrproject.org/4.2.0/develop/getting_started/index.html

Then, with the Python environment activated:

```sh
pip install west
west init -m https://github.com/zephyrproject-rtos/zephyr --mr v4.2.0 td-zephyr
cd td-zephyr
west update
west zephyr-export
pip install -r zephyr/scripts/requirements.txt
west sdk install
git clone https://github.com/shweatank/mirafra_zephyr.git
export TD_GPIO="$PWD/mirafra_zephyr/examples/custom-drivers/stm32f407_gpio"
```

Zephyr v4.2.0's `SDK_VERSION` file requests SDK 0.17.2. On an existing workspace,
keep its manifest and set `TD_GPIO` to the module's absolute path. An extracted
complete ZIP has the module in its `stm32f407_gpio` folder.

## 2. Blink the LED

Connect the board's ST-Link USB port. The green user LED is on **PD12**.
From the west workspace root:

```sh
# For an SDK build, remove a previous native-host toolchain selection.
unset ZEPHYR_TOOLCHAIN_VARIANT
unset CROSS_COMPILE
west build -p always -b stm32f4_disco "$TD_GPIO/samples/blink" -d build/td-gpio
west flash -d build/td-gpio
```

Expected on a working board: the LED changes state about every 500 ms. One full
on/off cycle takes about one second. This is a board acceptance check, not a
recorded physical run.

## 3. Use the button

```sh
west build -p always -b stm32f4_disco "$TD_GPIO/samples/button_led" -d build/td-button
west flash -d build/td-button
```

Press the user button on **PA0**. The green LED should follow the accepted press
and release. The app samples about every 10 ms and accepts a change after three
equal observations. This simple filter checks observations, rather than proving
a continuously stable voltage for a fixed duration.

Both examples disable serial/console output. Their visible result is the LED.
No USB-TTL adapter or additional button/LED wiring is required.

## 4. Understand three registers first

| Register | Think of it as |
| --- | --- |
| `MODER` | The pin's job: input or output. |
| `IDR` | The level the input sees. |
| `BSRR` | Set or clear selected output bits. |

For PD12, writing `0x00001000` to BSRR sets the output latch. Writing
`0x10000000` clears it. The driver changes only selected bits and preserves
neighboring pin settings. It enables the GPIO clock without resetting the port.

`ODR` holds the output latch, which the core reads for toggle. `PUPDR` chooses
the internal pull resistor. `OTYPER` selects push-pull in this driver. `OSPEEDR`
sets output edge characteristics; the app's sleep controls the blink interval.

## 5. Find an error

```sh
west debug -d build/td-gpio
```

In the matching Arm GDB:

```gdb
break td_gpio_init
break td_pin_configure
print td_gpio_error
```

Set initialization breakpoints before reset/continue if initialization already
finished. `td_gpio_error == 0` means the latest checked operation succeeded;
it does not prove the physical LED is wired or working correctly.

If the device is not ready, inspect the clock/init return value. If setup
succeeds, inspect MODER, ODR and IDR for the right port. GPIOA starts at
`0x40020000`; GPIOD starts at `0x40020c00` on this SoC. BSRR is a write-action
register, so inspect ODR for the resulting output-latch state.

## 6. Run the native tests

On a Linux host with native Zephyr build dependencies:

```sh
ZEPHYR_TOOLCHAIN_VARIANT=host west build -p always -b native_sim/native/64 \
  "$TD_GPIO/tests/core" -d build/td-gpio-core
build/td-gpio-core/zephyr/zephyr.exe
```

The tests execute the actual register core with modeled registers. They check
set/reset values, neighboring fields, configuration order and input reads. They
do not access an STM32 or test physical pin timing.

## 7. Try one small change

In `samples/blink/src/main.c`, change `DT_ALIAS(led0)` to `DT_ALIAS(led1)`.
Build and flash again. The board's orange LED on PD13 should now blink.

The existing overlay allows PD12 through PD15. It reserves other GPIOD pins,
and permits only PA0 on GPIOA. Keep ownership, the allowed mask and the actual
board connector/pin mapping in mind when extending the example.
