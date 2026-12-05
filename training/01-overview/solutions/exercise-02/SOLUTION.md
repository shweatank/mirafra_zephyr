# Exercise 2: worked solution

## Task
Run the threaded example and mark which output belongs to main and worker.

## Reasoning
A driver converts an API request into hardware operations. A subsystem adds a reusable service.

A vendor SDK release and an upstream Zephyr release can contain different changes.

## Reference behavior
The minimal app prints five heartbeats. The practical app interleaves main and worker output.

## Concrete answer and verification
The static worker prints worker messages and main prints main messages. The changed reference names both roles. Output order depends on readiness, priority and wake time, so compare counts and identity rather than demanding one interleaving.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A vendor SDK release and an upstream Zephyr release can contain different changes. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
