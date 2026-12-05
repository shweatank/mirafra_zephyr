# Exercise 1: worked solution

## Task
Change the protected counter increment and predict the final value.

## Reasoning
A read-modify-write expression such as counter++ contains multiple operations. Concurrent threads need a synchronization rule.

A mutex cannot be taken in an ISR.

## Reference behavior
The minimal threshold is 31000. The practical protected counter reaches 2000 after both workers finish.

## Concrete answer and verification
Change the threshold increment from 1000 to 2000. The protected result becomes 32000.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A mutex cannot be taken in an ISR. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
