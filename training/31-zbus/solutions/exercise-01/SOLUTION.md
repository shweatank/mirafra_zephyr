# Exercise 1: worked solution

## Task
Change the published value and identify every observer that receives it.

## Reasoning
Define the message type and channel, then connect observers to that channel.

A subscriber notification does not necessarily preserve a historical snapshot.

## Reference behavior
The listener observes each synchronous publication. The practical pipeline reports sequence, validity and alarm state.

## Concrete answer and verification
Change the initial synthetic publication from 25000 to 26000 mC. Every synchronous listener sees the new value for that publish.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A subscriber notification does not necessarily preserve a historical snapshot. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
