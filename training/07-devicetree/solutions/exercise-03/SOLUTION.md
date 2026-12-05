# Exercise 3: worked solution

## Task
Remove a required binding property and explain why configuration fails before compilation.

## Reasoning
An overlay modifies the board description at build time. A YAML binding validates device-specific properties.

Check build/zephyr/zephyr.dts to confirm the overlay affected the intended node.

## Reference behavior
The minimal app prints DT value=7. The virtual-driver application reads initial value 7 from its device.

## Concrete answer and verification
Remove initial-value from the training node to reproduce a binding error. Restore it because the binding marks the property required. Configuration should fail before C compilation when the required property is missing.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Check build/zephyr/zephyr.dts to confirm the overlay affected the intended node. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
