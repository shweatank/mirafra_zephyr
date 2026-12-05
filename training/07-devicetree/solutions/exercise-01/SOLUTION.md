# Exercise 1: worked solution

## Task
Change the training node value in app.overlay and read the new output.

## Reasoning
A node label names a node in source. An alias gives application code a stable selection name.

status = "okay" alone does not compile an unavailable driver.

## Reference behavior
The minimal app prints DT value=7. The virtual-driver application reads initial value 7 from its device.

## Concrete answer and verification
Change initial-value from 7 to 9 in app.overlay. The build-time DT example prints DT value=9 after rebuilding.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
status = "okay" alone does not compile an unavailable driver. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
