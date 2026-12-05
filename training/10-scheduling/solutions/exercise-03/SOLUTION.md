# Exercise 3: worked solution

## Task
A low-priority heartbeat never runs despite k_yield in a high-priority loop. Explain and repair the design.

## Reasoning
k_yield does not promise CPU time to lower-priority threads. Blocking or sleeping makes other eligible work possible.

Do not use a printed order as a proof of worst-case response time.

## Reference behavior
The logs show the bounded worker burst and main ticks. Compare order and delays between cooperative and preemptive variants.

## Concrete answer and verification
k_yield does not make a lower-priority thread eligible ahead of a ready higher-priority thread. Wait on an event, block for data or deliberately sleep when the task has no work.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Do not use a printed order as a proof of worst-case response time. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
