# Exercise 2: worked solution

## Task
Shorten the producer period and compare handler calls with the separate event count.

## Reasoning
Submitting the same pending work item can coalesce requests. Keep a separate count when every occurrence matters.

Expiry means eligible for submission. A busy queue adds execution delay.

## Reference behavior
Delayed work runs once after the rescheduled delay. The counted-work example reports event batches.

## Concrete answer and verification
The reference reduces the synthetic producer period to 20 ms. Compare the separately counted events with handler invocations. Equal counts on a quiet run do not prove that coalescing cannot occur under load.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Expiry means eligible for submission. A busy queue adds execution delay. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
