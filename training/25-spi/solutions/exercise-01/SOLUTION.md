# Exercise 1: worked solution

## Task
Change the transmit pattern and verify every returned byte in loopback.

## Reasoning
Match CPOL, CPHA, word width and maximum frequency to the peripheral protocol.

SPI loopback does not prove communication with a real external peripheral.

## Reference behavior
The wired PC3-PC2 loopback returns match=1. The practical app reports the first mismatched byte if comparison fails.

## Concrete answer and verification
The reference changes the transmit pattern. With PC3 wired to PC2, every returned byte must match at the selected mode and frequency.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
SPI loopback does not prove communication with a real external peripheral. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
