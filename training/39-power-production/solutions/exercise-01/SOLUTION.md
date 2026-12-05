# Exercise 1: worked solution

## Task
Compare the busy interval and sleep interval in the baseline example.

## Reasoning
A blocked application can allow idle time. The actual CPU state depends on the board policy and wake constraints.

Do not claim a current saving from a simulator state transition.

## Reference behavior
The practical runtime-PM device returns 42 and reports suspended after balanced transactions. Physical power remains a board test.

## Concrete answer and verification
The baseline performs 1000 us of bounded busy work, then sleeps for two seconds. Compare this activity schedule, but do not infer physical current from simulation.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Do not claim a current saving from a simulator state transition. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
