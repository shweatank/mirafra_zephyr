# Exercise 3: worked solution

## Task
The consumer cannot link the module function. Check module discovery and source inclusion separately.

## Reasoning
The module CMake file adds the reusable library, while its public headers expose the intended API.

Check build configuration output to confirm the intended module was found.

## Reference behavior
The consumer prints module alarm=1 from the local reusable policy module.

## Concrete answer and verification
Read module-discovery output, module.yml paths, the module CMakeLists source list and the consumer link dependency. A header declaration alone does not supply the linked implementation.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Check build configuration output to confirm the intended module was found. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
