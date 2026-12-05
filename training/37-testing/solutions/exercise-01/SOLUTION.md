# Exercise 1: worked solution

## Task
Add a boundary assertion at the alarm threshold.

## Reasoning
Make expected behavior explicit, including boundaries and error returns.

A mocked register test cannot prove an electrical waveform or real interrupt latency.

## Reference behavior
The minimal Ztest suite passes three boundary cases. The practical suite passes six policy cases.

## Concrete answer and verification
The minimal suite checks 29999, 30000 and 30001 against a 30000 threshold. Add the boundary assertion before changing implementation. All three expectations come from the stated inclusive threshold rule.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A mocked register test cannot prove an electrical waveform or real interrupt latency. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
