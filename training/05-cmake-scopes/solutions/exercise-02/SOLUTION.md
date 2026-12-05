# Exercise 2: worked solution

## Task
Add a header-only INTERFACE helper and link it to the application.

## Reasoning
PUBLIC applies a requirement to the target and also propagates it to consumers.

A source listed PUBLIC may propagate as a source to consumers. Avoid exporting implementation .c files accidentally.

## Reference behavior
The minimal app prints alarm=1. The practical app prints milli_c=31000 alarm=1.

## Concrete answer and verification
The practical reference declares `add_library(td_units INTERFACE)`, assigns its helper include path with INTERFACE, and links app to td_units. The helper converts 31 C to 31000 mC before policy evaluation.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A source listed PUBLIC may propagate as a source to consumers. Avoid exporting implementation .c files accidentally. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
