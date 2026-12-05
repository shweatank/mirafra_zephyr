# Exercise 2: worked solution

## Task
Create a bounded fade up and down without blocking other application threads.

## Reasoning
Frequency is the reciprocal of the period. Changing frequency can change timer resolution and peripheral limits.

A successful API return needs waveform confirmation on real hardware.

## Reference behavior
PD12 receives a 1 kHz PWM waveform. The minimal duty is 25 percent and the practical fade changes pulse duration.

## Concrete answer and verification
The practical reference produces 21 bounded steps, waits 50 ms between steps and returns at zero duty. A separate thread can continue while the fade sleeps.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A successful API return needs waveform confirmation on real hardware. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
