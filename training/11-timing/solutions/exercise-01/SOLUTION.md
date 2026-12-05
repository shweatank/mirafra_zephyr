# Exercise 1: worked solution

## Task
Change the one-shot duration and record the reported expiry count.

## Reasoning
Uptime measures elapsed time since boot. A cycle counter has target-specific frequency and wrap behavior.

A counter wrap or clock-frequency change can invalidate a naive timing calculation.

## Reference behavior
The one-shot reports one expiry. The absolute-deadline example reports five releases and their observed lateness.

## Concrete answer and verification
Change the one-shot delay from 500 ms to 250 ms. k_timer_status_sync still returns one expiry, and the next status read returns zero because reading consumes the recorded count.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A counter wrap or clock-frequency change can invalidate a naive timing calculation. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
