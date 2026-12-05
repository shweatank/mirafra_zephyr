# Exercise 3: worked solution

## Task
Draw a two-lock deadlock and repair it with a documented lock order.

## Reasoning
Priority inheritance can temporarily raise the owner priority when a more urgent thread waits. It does not prevent every timing problem.

volatile does not make a shared increment atomic or establish a complete synchronization protocol.

## Reference behavior
The minimal threshold is 31000. The practical protected counter reaches 2000 after both workers finish.

## Concrete answer and verification
Thread A holding lock1 while waiting for lock2 and B holding lock2 while waiting for lock1 creates a cycle. Require both paths to acquire lock1 then lock2, and release in reverse order.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
volatile does not make a shared increment atomic or establish a complete synchronization protocol. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
