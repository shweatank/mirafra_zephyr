# Exercise 3: worked solution

## Task
A failed transaction leaves an old value marked fresh. Add a validity flag and separate last-good data from current status.

## Reasoning
i2c_write_read_dt performs the common register-selection and read sequence. Decode returned bytes according to the sensor datasheet.

A node in Devicetree does not confirm that a device acknowledges on the physical bus.

## Reference behavior
A connected TMP102 produces signed milli-Celsius values. A missing device produces an error with valid=0.

## Concrete answer and verification
Publish a record with valid=false and the current failure code. Keep last-good value and timestamp in separate fields if the product needs them. Do not silently relabel old data as a new reading.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A node in Devicetree does not confirm that a device acknowledges on the physical bus. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
