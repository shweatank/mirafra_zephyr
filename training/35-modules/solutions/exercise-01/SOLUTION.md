# Exercise 1: worked solution

## Task
Change the policy function in the local module and rebuild its consumer.

## Reasoning
zephyr/module.yml identifies the module build and Kconfig entry points.

A folder named module does not automatically register a Zephyr module.

## Reference behavior
The consumer prints module alarm=1 from the local reusable policy module.

## Concrete answer and verification
Change the reusable module threshold comparison input or function policy, rebuild, and observe the consumer result. The consumer includes only td_policy.h.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A folder named module does not automatically register a Zephyr module. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
