# Exercise 3: worked solution

## Task
A request targets a reserved pin. Explain how the driver rejects it and why the mask protects other board functions.

## Reasoning
MODER chooses pin mode. IDR reads inputs. BSRR sets or resets selected output bits without a port-wide read-modify-write.

Preserve the pin mask and board ownership rules. Direct register writes can bypass driver locking.

## Reference behavior
The custom GPIO API path blinks PD12 and makes the LED follow the debounced PA0 input. Verify on hardware.

## Concrete answer and verification
Check gpio-reserved-ranges and the driver pin mask. Reject a reserved pin rather than changing unrelated MODER or BSRR bits. Some API-level assertions can reject invalid requests before driver entry.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Preserve the pin mask and board ownership rules. Direct register writes can bypass driver locking. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
