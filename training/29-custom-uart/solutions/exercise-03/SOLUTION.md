# Exercise 3: worked solution

## Task
A baud change uses the CPU clock instead of the USART peripheral clock. Trace and correct the clock lookup.

## Reasoning
Read status and data in the documented sequence. RX error handling and buffer overflow need explicit counters and policy.

For a physical loopback join PA2 to PA3. Use compatible 3.3 V logic and a common ground for an external peer.

## Reference behavior
The echo lab returns input. The PA2-PA3 loopback lab validates its transmitted pattern through the private API.

## Concrete answer and verification
Use clock_control_get_rate on the USART peripheral clock source. The CPU core clock can differ from APB1. The supplied module keeps the baud calculation helper separate so its input and range checks can be tested.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
For a physical loopback join PA2 to PA3. Use compatible 3.3 V logic and a common ground for an external peer. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
