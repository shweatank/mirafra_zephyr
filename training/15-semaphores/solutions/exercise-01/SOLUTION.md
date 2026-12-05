# Exercise 1: worked solution

## Task
Give twice before taking and compare semaphore limits one and two.

## Reasoning
A binary semaphore has a limit of one. Repeated gives while full do not record extra occurrences.

A token does not carry an event payload. Use a message queue when each notification needs data.

## Reference behavior
With limit one, the second nonblocking take fails. Timer notifications wake the practical worker.

## Concrete answer and verification
Change the semaphore limit from one to two. Both nonblocking takes now succeed and the final available count is zero.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A token does not carry an event payload. Use a message queue when each notification needs data. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
