# Exercise 1: worked solution

## Task
Change queue depth and record the accepted and rejected puts.

## Reasoning
k_msgq_put copies one record. k_msgq_get copies a record into consumer storage.

An ISR put must use K_NO_WAIT.

## Reference behavior
Consumers receive accepted records. Slowing the worker causes reported overload or sequence gaps.

## Concrete answer and verification
Change queue capacity from four to two. Preserve the producer timeout, then compare accepted sequence numbers and rejected puts. The exact interleaving is target-dependent.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
An ISR put must use K_NO_WAIT. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
