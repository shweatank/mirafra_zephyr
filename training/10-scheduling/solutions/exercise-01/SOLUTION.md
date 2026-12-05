# Exercise 1: worked solution

## Task
Change the worker priority and predict the first output before running.

## Reasoning
Lower numerical priority means higher scheduling priority. Negative priorities are cooperative. Nonnegative priorities are preemptive.

Use bounded CPU work. Busy waiting and sleeping have very different scheduling effects.

## Reference behavior
The logs show the bounded worker burst and main ticks. Compare order and delays between cooperative and preemptive variants.

## Concrete answer and verification
Change worker priority from 5 to 2. Compare its eligibility with main and predict the effect at the delayed start. Main still sleeps between ticks.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Use bounded CPU work. Busy waiting and sleeping have very different scheduling effects. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
