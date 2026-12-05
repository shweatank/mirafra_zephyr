# Exercise 1: worked solution

## Task
Print k_is_in_isr from the supplied context example and explain both results.

## Reasoning
Mark the execution context of every callback. Timer expiry and work handlers run in different contexts.

A synthetic timer event demonstrates a handoff, not physical GPIO interrupt latency.

## Reference behavior
Context output distinguishes the timer ISR and a thread. The queue example reports copied records and dropped puts.

## Concrete answer and verification
Timer expiry should report interrupt context, while the work handler reports thread context. Do not interpret a software timer as an external IRQ latency measurement.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A synthetic timer event demonstrates a handoff, not physical GPIO interrupt latency. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
