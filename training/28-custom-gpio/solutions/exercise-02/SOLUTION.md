# Exercise 2: worked solution

## Task
Add a second allowed LED pin and explain its BSRR set/reset masks.

## Reasoning
Constant configuration stores the register base and clock information. Runtime data stores shared state and locking.

Preserve the pin mask and board ownership rules. Direct register writes can bypass driver locking.

## Reference behavior
The custom GPIO API path blinks PD12 and makes the LED follow the debounced PA0 input. Verify on hardware.

## Concrete answer and verification
Choose an allowed PD13–PD15 output in the supplied mask and configure it through the custom GPIO API. A set mask is BIT(pin), and reset uses BIT(pin+16) in BSRR. The solution guide preserves the driver mask.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Preserve the pin mask and board ownership rules. Direct register writes can bypass driver locking. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
