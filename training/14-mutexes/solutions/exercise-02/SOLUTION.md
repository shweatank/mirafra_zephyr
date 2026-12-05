# Exercise 2: worked solution

## Task
Add a second protected field and update both under the same mutex.

## Reasoning
The thread that locks the mutex owns it. Unlock from the owner and keep the protected section bounded.

volatile does not make a shared increment atomic or establish a complete synchronization protocol.

## Reference behavior
The minimal threshold is 31000. The practical protected counter reaches 2000 after both workers finish.

## Concrete answer and verification
The solution adds mirrored_counter and increments it under the same mutex as counter. After both workers signal completion, both values are 2000. The invariant holds at every unlock boundary.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
volatile does not make a shared increment atomic or establish a complete synchronization protocol. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
