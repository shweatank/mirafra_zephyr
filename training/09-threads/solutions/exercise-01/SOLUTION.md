# Exercise 1: worked solution

## Task
Change the worker sleep interval and identify its output.

## Reasoning
A ready thread can run. A blocked thread waits for a condition or timeout.

Do not pass a pointer to a short-lived local object to a worker that may outlive it.

## Reference behavior
The static app prints worker and main messages. The dynamic app joins its worker and prints result=42.

## Concrete answer and verification
Change the worker sleep from 200 ms to 100 ms. Keep main at 400 ms. Compare worker/main output counts and explain the new ready times.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Do not pass a pointer to a short-lived local object to a worker that may outlive it. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
