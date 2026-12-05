# Exercise 1: worked solution

## Task
Change CONFIG_TD_PERIOD_MS and observe the heartbeat interval.

## Reasoning
Define an application symbol in Kconfig with its type, help text, default and valid range.

CONFIG_ names in C come from generated configuration. Do not invent undefined symbols in prj.conf.

## Reference behavior
The output includes the configured period. Applying debug.conf changes the resolved period to 50 ms.

## Concrete answer and verification
Set CONFIG_TD_PERIOD_MS=200 in prj.conf. Confirm .config contains that value and the output identifies a 200 ms period.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
CONFIG_ names in C come from generated configuration. Do not invent undefined symbols in prj.conf. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
