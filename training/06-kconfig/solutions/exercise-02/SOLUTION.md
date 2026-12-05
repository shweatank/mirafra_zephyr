# Exercise 2: worked solution

## Task
Create a debug.conf fragment that overrides the period, then inspect the final .config.

## Reasoning
Request a value in prj.conf. Read the final value from .config after configuration.

A visible menu option does not guarantee every board can support its feature.

## Reference behavior
The output includes the configured period. Applying debug.conf changes the resolved period to 50 ms.

## Concrete answer and verification
Use `west build ... -- -DEXTRA_CONF_FILE=debug.conf`. The fragment selects CONFIG_TD_PERIOD_MS=50. Check the final .config instead of assuming the fragment won.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A visible menu option does not guarantee every board can support its feature. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
