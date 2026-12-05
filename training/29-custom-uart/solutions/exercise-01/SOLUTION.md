# Exercise 1: worked solution

## Task
Change the echo application greeting and identify the TX path through the driver.

## Reasoning
USART2 uses PA2 for TX and PA3 for RX with the required alternate function. The APB clock rate affects the baud divisor.

This private driver does not implement all Zephyr UART subsystem operations or DMA.

## Reference behavior
The echo lab returns input. The PA2-PA3 loopback lab validates its transmitted pattern through the private API.

## Concrete answer and verification
Modify only the echo greeting, then trace the private API wrapper, driver TX operation, hardware try_tx helper and USART data register write. Keep the buffer lifetime valid.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
This private driver does not implement all Zephyr UART subsystem operations or DMA. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
