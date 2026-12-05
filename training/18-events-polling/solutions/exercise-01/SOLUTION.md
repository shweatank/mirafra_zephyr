# Exercise 1: worked solution

## Task
Post the same event bit twice and compare it with the atomic event count.

## Reasoning
k_event_post sets bits. A bit records a condition, rather than counting repeated occurrences.

Be explicit about who clears event bits and when.

## Reference behavior
The event example prints flags=1 count=1. Poll readiness precedes the actual resource take.

## Concrete answer and verification
The reference posts BIT(0) twice and increments the atomic count twice. The reported flags remain one while count becomes two.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Be explicit about who clears event bits and when. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
