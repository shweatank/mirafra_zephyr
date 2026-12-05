# Exercise 2: worked solution

## Task
Add a named settings key with length and value validation.

## Reasoning
NVS mounts a defined flash area and stores small records by ID. Check mount, read and write results.

Do not copy an arbitrary flash layout over a bootloader or application region.

## Reference behavior
NVS increments its stored count on each run with the same backing file. Settings first saves 31000 and later loads it.

## Concrete answer and verification
Add a second settings key only after validating its name, exact length and legal range in the handler. The supplied reference demonstrates these checks for td/threshold and change-only saving.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Do not copy an arbitrary flash layout over a bootloader or application region. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
