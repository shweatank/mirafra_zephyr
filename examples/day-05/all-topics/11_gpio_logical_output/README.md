# Example 11: GPIO output and active-low flags

**Hardware GPIO**

Let devicetree translate logical active state into the correct electrical level.

**How it works**

gpio_pin_set_dt applies the active-low flag in the GPIO specification. Logical 1 requests the LED active state even if the physical pin must go low.

**Expected observation**

The LED follows logical off/on requests. Verify the board LED polarity.

**Try this change**

Compare gpio_pin_get_dt with gpio_pin_get_raw from the API on the actual controller. Do not change DTS polarity unless the schematic supports the change.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/11_gpio_logical_output -d build/day5-11
```

Then flash using `west flash -d build/day5-11`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
