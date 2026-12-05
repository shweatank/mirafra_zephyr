# Exercise 2: worked solution

## Task
Count received bytes in the IRQ example and report them from a worker.

## Reasoning
uart_poll_in reports whether a byte was available. uart_poll_out can wait while the transmitter becomes ready.

Multiple readers of the same UART can consume each other's bytes.

## Reference behavior
A terminal receives the greeting. The IRQ example reports bytes without a polling receive loop.

## Concrete answer and verification
The IRQ callback drains RX into a bounded queue. Add the reporting count in the consumer context and account for rejected queue puts. Inspect state through a debugger when the console is disabled.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Multiple readers of the same UART can consume each other's bytes. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
