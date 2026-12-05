# Exercise 1: worked solution

## Task
Change the configured address to an unused value and record the error.

## Reasoning
Use the 7-bit device address expected by Zephyr. A datasheet may also show address bytes that include the read/write bit.

The supplied STM32 lab uses I2C1 PB6/PB9 and an external TMP102 at 0x48.

## Reference behavior
A connected TMP102 produces signed milli-Celsius values. A missing device produces an error with valid=0.

## Concrete answer and verification
The exercise starter uses address 0x49 while the wired sensor remains at 0x48. Record the controller error, then restore reg=<0x48> in the solution.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
The supplied STM32 lab uses I2C1 PB6/PB9 and an external TMP102 at 0x48. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
