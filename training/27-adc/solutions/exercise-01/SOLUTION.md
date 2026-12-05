# Exercise 1: worked solution

## Task
Read PA1 at ground and at a measured safe voltage and record the raw values.

## Reasoning
Configure a channel and a sequence before reading. adc_dt_spec can carry channel configuration from Devicetree.

Do not drive PA1 above the allowed MCU input voltage.

## Reference behavior
The app prints raw counts, conversion return code, and millivolts when conversion succeeds. Compare against a meter.

## Concrete answer and verification
Apply ground, then a measured safe input. Record raw counts, configured resolution, reference assumptions and conversion return. Expected ideal values depend on the actual reference.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Do not drive PA1 above the allowed MCU input voltage. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
