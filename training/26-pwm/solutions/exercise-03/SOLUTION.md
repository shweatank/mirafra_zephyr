# Exercise 3: worked solution

## Task
A GPIO task also toggles PD12. Remove the competing owner and identify the pinmux evidence.

## Reasoning
Use a pwm_dt_spec to select the timer channel and polarity from Devicetree.

A successful API return needs waveform confirmation on real hardware.

## Reference behavior
PD12 receives a 1 kHz PWM waveform. The minimal duty is 25 percent and the practical fade changes pulse duration.

## Concrete answer and verification
Reserve TIM4 CH1/PD12 for PWM. Remove GPIO writes to PD12 and check the resolved pinctrl. A pin can only implement the selected hardware function at one time.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A successful API return needs waveform confirmation on real hardware. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
