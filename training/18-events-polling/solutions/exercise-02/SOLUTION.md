# Exercise 2: worked solution

## Task
Extend the polling example with a separate stop signal.

## Reasoning
Choose whether all requested bits or any requested bit must be present.

Do not assume k_poll removes a semaphore token or queue item.

## Reference behavior
The event example prints flags=1 count=1. Poll readiness precedes the actual resource take.

## Concrete answer and verification
The solution creates a second stop semaphore and polls an array of two readiness events. It consumes the object after observing its ready state.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Do not assume k_poll removes a semaphore token or queue item. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
