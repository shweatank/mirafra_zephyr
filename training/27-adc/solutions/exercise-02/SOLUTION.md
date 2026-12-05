# Exercise 2: worked solution

## Task
Average several samples and report both raw average and converted millivolts.

## Reasoning
Resolution describes the number of digital levels. Reference and gain define the voltage scale.

Voltage conversion can be unavailable if the driver cannot supply a valid reference value. Check its return code.

## Reference behavior
The app prints raw counts, conversion return code, and millivolts when conversion succeeds. Compare against a meter.

## Concrete answer and verification
The practical reference accumulates eight samples in int32_t, averages the raw values and calls adc_raw_to_millivolts_dt. Compare its result and noise spread with individual readings.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Voltage conversion can be unavailable if the driver cannot supply a valid reference value. Check its return code. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
