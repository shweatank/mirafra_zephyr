# Exercise 3: worked solution

## Task
A write loop stores unchanged data continuously. Add change detection and an explicit save policy.

## Reasoning
settings separates named configuration from the chosen persistence backend. Register a handler before loading.

Do not copy an arbitrary flash layout over a bootloader or application region.

## Reference behavior
NVS increments its stored count on each run with the same backing file. Settings first saves 31000 and later loads it.

## Concrete answer and verification
Compare incoming value with current state and call settings_save_one only when a meaningful change occurs. Update the in-memory state after successful persistence, and choose a documented wear/latency policy.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Do not copy an arbitrary flash layout over a bootloader or application region. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
