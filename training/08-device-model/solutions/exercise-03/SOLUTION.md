# Exercise 3: worked solution

## Task
Diagnose a NULL output pointer. Add an -EINVAL guard and a test proving state remains unchanged.

## Reasoning
DEVICE_DT_INST_DEFINE registers an instance. DT_INST_FOREACH_STATUS_OKAY expands the definition for enabled matching nodes.

Preserve output values when a read fails and document error codes.

## Reference behavior
The minimal counter starts at 7. The practical app demonstrates independent device values 10 and 100.

## Concrete answer and verification
Guard a NULL output pointer before taking the data lock or writing through it, then return -EINVAL. The corrected minimal driver includes this guard. Its existing state remains untouched on failure.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Preserve output values when a read fails and document error codes. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
