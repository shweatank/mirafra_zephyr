# Exercise 3: worked solution

## Task
A build-only result is reported as passing hardware tests. Correct the report and identify the missing execution.

## Reasoning
A testcase.yaml describes scenarios and platform selection. ZTEST_SUITE groups test cases.

Avoid tests that simply repeat the implementation formula without an independent expected result.

## Reference behavior
The minimal Ztest suite passes three boundary cases. The practical suite passes six policy cases.

## Concrete answer and verification
Report compile-only as built, simulator runtime as simulator-tested and physical execution as hardware-tested. Keep the exact command and test report for each claim.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Avoid tests that simply repeat the implementation formula without an independent expected result. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
