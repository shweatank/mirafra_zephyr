# Exercise 1: worked solution

## Task
Change the LED period and select led1 through an overlay.

## Reasoning
A gpio_dt_spec carries the controller, pin and flags from Devicetree.

Logical active and physical high differ for an active-low signal.

## Reference behavior
PD12 blinks. A debounced PA0 press produces one accepted event after the input settles.

## Concrete answer and verification
Change the blink interval to 250 ms. For hardware selection, the supplied solution overlay sets led0 to orange_led_3, which resolves to PD13.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Logical active and physical high differ for an active-low signal. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
