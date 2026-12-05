# Exercise 2: worked solution

## Task
Disconnect and reconnect the sensor while the practical example performs bounded retries.

## Reasoning
SCL and SDA need suitable pull-ups and compatible voltage. Confirm the actual pin assignment.

A node in Devicetree does not confirm that a device acknowledges on the physical bus.

## Reference behavior
A connected TMP102 produces signed milli-Celsius values. A missing device produces an error with valid=0.

## Concrete answer and verification
The practical reference tries each read at most three times, sleeps between failed attempts, and publishes valid=0 if all fail. Reconnection can recover on the next sampling round.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A node in Devicetree does not confirm that a device acknowledges on the physical bus. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
