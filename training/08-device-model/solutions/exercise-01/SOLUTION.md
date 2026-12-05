# Exercise 1: worked solution

## Task
Change one instance initial-value and verify only that instance changes.

## Reasoning
config describes fixed instance properties. data holds state that changes while the program runs.

Share implementation functions, while keeping per-instance runtime data separate.

## Reference behavior
The minimal counter starts at 7. The practical app demonstrates independent device values 10 and 100.

## Concrete answer and verification
Change the minimal td0 initial-value to 9. The solution also updates the demonstration check from 7 to 9 so the app still reflects its intended result.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Share implementation functions, while keeping per-instance runtime data separate. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
