# Exercise 2: worked solution

## Task
Increase the block length and report the first mismatch index.

## Reasoning
A full-duplex transfer clocks a receive bit while sending a transmit bit. Sending dummy bytes can generate clocks for a read.

Check pin conflicts, including the board ADC pin configuration, before wiring.

## Reference behavior
The wired PC3-PC2 loopback returns match=1. The practical app reports the first mismatched byte if comparison fails.

## Concrete answer and verification
The practical solution increases the block from 64 to 96 bytes and retains the first-mismatch report. Increase only within the controller, stack and test limits.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Check pin conflicts, including the board ADC pin configuration, before wiring. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
