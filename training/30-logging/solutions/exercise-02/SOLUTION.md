# Exercise 2: worked solution

## Task
Add a bounded periodic diagnostic summary for counts, failures and queue drops.

## Reasoning
printk is useful for small direct messages. Logging can defer processing, depending on configuration.

A pointer logged for deferred processing must remain valid under the selected API contract.

## Reference behavior
Information, debug and warning messages follow configured filtering. Diagnostics reports counters and stack-query results.

## Concrete answer and verification
Aggregate counters over a bounded interval and log one summary in a worker. The diagnostics example exposes named worker and stack evidence. Keep high-rate event handling separate from formatted output.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A pointer logged for deferred processing must remain valid under the selected API contract. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
