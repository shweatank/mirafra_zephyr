# Exercise 1: worked solution

## Task
Replace reschedule with schedule and compare the execution time.

## Reasoning
A work handler runs in thread context. The system workqueue shares its execution time across users.

A blocking system-workqueue handler delays other users of that queue.

## Reference behavior
Delayed work runs once after the rescheduled delay. The counted-work example reports event batches.

## Concrete answer and verification
The starter uses schedule for the second request. An existing one-second delay stays in effect. The corrected reference uses reschedule so the deadline moves to 250 ms after the second request.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A blocking system-workqueue handler delays other users of that queue. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
