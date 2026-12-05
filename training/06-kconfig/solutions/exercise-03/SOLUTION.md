# Exercise 3: worked solution

## Task
Request a value outside the allowed range. Explain the configuration warning and repair the input.

## Reasoning
depends on limits availability. select can force another symbol without satisfying all of its dependencies.

A visible menu option does not guarantee every board can support its feature.

## Reference behavior
The output includes the configured period. Applying debug.conf changes the resolved period to 50 ms.

## Concrete answer and verification
A request such as CONFIG_TD_PERIOD_MS=1 violates range 10–5000. Read the warning, choose a supported value, and rebuild. Do not edit generated autoconf.h.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A visible menu option does not guarantee every board can support its feature. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
