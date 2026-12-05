# Exercise 3: worked solution

## Task
A worker waits forever after clearing a bit too early. Describe and repair the event-reset protocol.

## Reasoning
Polling reports readiness. The worker must still perform the actual take or get operation.

Do not assume k_poll removes a semaphore token or queue item.

## Reference behavior
The event example prints flags=1 count=1. Poll readiness precedes the actual resource take.

## Concrete answer and verification
Define one clear owner for clearing bits. If the design needs occurrence counting, replace the bit with a counter or record queue. Clearing must not discard a new condition that a producer posted concurrently.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Do not assume k_poll removes a semaphore token or queue item. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
