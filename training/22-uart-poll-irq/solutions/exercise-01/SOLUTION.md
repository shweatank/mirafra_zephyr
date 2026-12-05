# Exercise 1: worked solution

## Task
Transmit a changed greeting and verify the terminal uses the configured baud rate.

## Reasoning
Match baud rate, data bits, stop bits and parity between peers. Cross TX to RX and share ground.

Do not attach RS-232 voltage levels to STM32 TTL pins.

## Reference behavior
A terminal receives the greeting. The IRQ example reports bytes without a polling receive loop.

## Concrete answer and verification
Change the greeting bytes in persistent storage and keep the configured 115200 8N1 terminal. Trace uart_poll_out for each transmitted byte.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Do not attach RS-232 voltage levels to STM32 TTL pins. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
