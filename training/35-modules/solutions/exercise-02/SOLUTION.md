# Exercise 2: worked solution

## Task
Expose an application configuration value through the module Kconfig.

## Reasoning
ZEPHYR_EXTRA_MODULES can add a local module before find_package(Zephyr). A west-managed module can be discovered through the workspace.

Check build configuration output to confirm the intended module was found.

## Reference behavior
The consumer prints module alarm=1 from the local reusable policy module.

## Concrete answer and verification
The practical solution adds CONFIG_TD_POLICY_THRESHOLD to the module Kconfig and uses the resolved value in the consumer. The module is registered before find_package(Zephyr).

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Check build configuration output to confirm the intended module was found. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
