# Exercise 3: worked solution

## Task
A high-rate ISR prints every edge. Move reporting to a thread and keep an ISR-safe counter.

## Reasoning
Include sequence numbers and error codes. Keep message rate bounded in frequently executed paths.

A pointer logged for deferred processing must remain valid under the selected API contract.

## Reference behavior
Information, debug and warning messages follow configured filtering. Diagnostics reports counters and stack-query results.

## Concrete answer and verification
Use an ISR-safe atomic counter, then report snapshots from a thread. Compare behavior with the documented log level and backend rather than treating logging as free.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A pointer logged for deferred processing must remain valid under the selected API contract. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
