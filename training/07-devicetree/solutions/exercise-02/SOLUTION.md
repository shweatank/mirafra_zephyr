# Exercise 2: worked solution

## Task
Add a second virtual-counter instance with a different initial value.

## Reasoning
chosen properties identify a system role such as the console. They do not create a driver by themselves.

Check build/zephyr/zephyr.dts to confirm the overlay affected the intended node.

## Reference behavior
The minimal app prints DT value=7. The virtual-driver application reads initial value 7 from its device.

## Concrete answer and verification
The reference adds td1 with initial-value 100, instantiates it through the same driver macro, and reads both devices independently.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Check build/zephyr/zephyr.dts to confirm the overlay affected the intended node. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
