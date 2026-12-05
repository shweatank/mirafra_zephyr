# Exercise 1: worked solution

## Task
Change the public include directory to PRIVATE and record the caller compilation failure.

## Reasoning
PRIVATE applies a requirement to the target itself. Its consumers do not inherit that requirement.

These keywords control target usage requirements. They do not implement C access control.

## Reference behavior
The minimal app prints alarm=1. The practical app prints milli_c=31000 alarm=1.

## Concrete answer and verification
The exercise starter intentionally changes the td_policy public include path to PRIVATE. td_policy still finds its header, but app cannot include it. Restore PUBLIC in the solution. Keep the internal directory PRIVATE.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
These keywords control target usage requirements. They do not implement C access control. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
