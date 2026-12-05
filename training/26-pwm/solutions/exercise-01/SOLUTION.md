# Exercise 1: worked solution

## Task
Set the duty cycle to 25 percent and calculate the pulse width.

## Reasoning
Duty cycle is pulse duration divided by period. Keep pulse duration between zero and the period.

Human brightness perception is nonlinear. A linear duty ramp does not guarantee a perceptually linear fade.

## Reference behavior
PD12 receives a 1 kHz PWM waveform. The minimal duty is 25 percent and the practical fade changes pulse duration.

## Concrete answer and verification
At period 1 ms, use pulse 250 us for 25 percent duty. The supplied minimal reference already implements it. Measure period and active width with a scope.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Human brightness perception is nonlinear. A linear duty ramp does not guarantee a perceptually linear fade. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
