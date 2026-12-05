# Exercise 3: worked solution

## Task
The code assumes every raw unit is one millivolt. Replace that assumption with adc_raw_to_millivolts_dt.

## Reasoning
The supplied lab reads ADC1 channel 1 on PA1. Keep the voltage within the board input limits and share ground.

Voltage conversion can be unavailable if the driver cannot supply a valid reference value. Check its return code.

## Reference behavior
The app prints raw counts, conversion return code, and millivolts when conversion succeeds. Compare against a meter.

## Concrete answer and verification
Use the configured ADC parameters through adc_raw_to_millivolts_dt and check its return code. If conversion is unsupported, report raw counts plus the missing reference information.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Voltage conversion can be unavailable if the driver cannot supply a valid reference value. Check its return code. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
