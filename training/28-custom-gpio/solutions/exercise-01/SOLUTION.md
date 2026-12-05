# Exercise 1: worked solution

## Task
Change the blink period while keeping the custom driver module unchanged.

## Reasoning
The public GPIO wrapper dispatches through the driver API table to the custom functions.

The supplied driver covers a small documented subset. GPIO interrupts and open-drain output are outside its scope.

## Reference behavior
The custom GPIO API path blinks PD12 and makes the LED follow the debounced PA0 input. Verify on hardware.

## Concrete answer and verification
Change the application sleep from 500 ms to 250 ms. The module source remains unchanged, proving the public application behavior can vary independently.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
The supplied driver covers a small documented subset. GPIO interrupts and open-drain output are outside its scope. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
