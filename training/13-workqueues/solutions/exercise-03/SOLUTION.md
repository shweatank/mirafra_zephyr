# Exercise 3: worked solution

## Task
A work item points into a returned stack frame. Fix its lifetime and synchronize shutdown.

## Reasoning
k_work_schedule keeps an existing delay. k_work_reschedule changes the pending deadline.

Expiry means eligible for submission. A busy queue adds execution delay.

## Reference behavior
Delayed work runs once after the rescheduled delay. The counted-work example reports event batches.

## Concrete answer and verification
Use static storage or an owner object that outlives every pending/running use. Stop the source, then use an appropriate synchronized cancel or flush before freeing the owner.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Expiry means eligible for submission. A busy queue adds execution delay. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
