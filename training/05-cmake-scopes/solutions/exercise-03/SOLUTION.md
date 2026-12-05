# Exercise 3: worked solution

## Task
A consumer cannot find td_policy.h. Fix the target requirement instead of adding a global include directory.

## Reasoning
INTERFACE propagates a requirement to consumers without applying it to compilation of the declaring target.

A source listed PUBLIC may propagate as a source to consumers. Avoid exporting implementation .c files accidentally.

## Reference behavior
The minimal app prints alarm=1. The practical app prints milli_c=31000 alarm=1.

## Concrete answer and verification
Change `target_include_directories(td_policy PRIVATE include)` to PUBLIC for the exported API directory. Avoid a global include_directories call, which can conceal an incorrect target dependency.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A source listed PUBLIC may propagate as a source to consumers. Avoid exporting implementation .c files accidentally. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
