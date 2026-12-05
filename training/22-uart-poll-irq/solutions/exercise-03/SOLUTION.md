# Exercise 3: worked solution

## Task
A shell and the laboratory callback share USART2. Give the UART one owner and explain the configuration change.

## Reasoning
An interrupt callback updates IRQ state and services the peripheral FIFO until the relevant condition is handled.

Multiple readers of the same UART can consume each other's bytes.

## Reference behavior
A terminal receives the greeting. The IRQ example reports bytes without a polling receive loop.

## Concrete answer and verification
Disable shell, console, logging backends and other consumers of the laboratory UART, or move the lab to another verified instance. The provided project disables console ownership.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Multiple readers of the same UART can consume each other's bytes. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
