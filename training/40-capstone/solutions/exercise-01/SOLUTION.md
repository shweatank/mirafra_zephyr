# Exercise 1: worked solution

## Task
Change the alarm threshold and predict which synthetic samples trigger it.

## Reasoning
Acquisition publishes timestamped readings with explicit validity. Processing owns the alarm policy.

The included simulator capstone does not claim a physical sensor, radio or signed update integration.

## Reference behavior
The native pipeline publishes valid and invalid synthetic records, saves/loads threshold 31000, and reports invalid=1 dropped=0 under normal load.

## Concrete answer and verification
Change the synthetic alarm threshold from 30000 to 31000 in the minimal policy. Compare valid samples against the new inclusive threshold. The invalid sample must never report an active alarm.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
The included simulator capstone does not claim a physical sensor, radio or signed update integration. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
