# Exercise 2: worked solution

## Task
Add synthetic processing time and compare relative timing with the absolute-deadline example.

## Reasoning
Repeated relative sleeps include processing time. Absolute deadlines help control drift.

A binary semaphore can combine several timer notifications into one available token.

## Reference behavior
The one-shot reports one expiry. The absolute-deadline example reports five releases and their observed lateness.

## Concrete answer and verification
Change the bounded simulated work from 1000 us to 20000 us. The absolute-deadline example continues incrementing the target time by 100 ms. A relative sleep after work adds the work time to each period. Compare actual timestamps.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A binary semaphore can combine several timer notifications into one available token. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
