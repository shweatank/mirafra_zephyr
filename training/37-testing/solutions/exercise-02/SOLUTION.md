# Exercise 2: worked solution

## Task
Add invalid-input and recovery tests to the practical policy suite.

## Reasoning
Keep pure policy logic separate from hardware access so useful behavior can be exercised without a board.

Avoid tests that simply repeat the implementation formula without an independent expected result.

## Reference behavior
The minimal Ztest suite passes three boundary cases. The practical suite passes six policy cases.

## Concrete answer and verification
The practical suite checks a NULL output pointer, invalid threshold with unchanged output, and recovery on the next valid call. All six runtime cases must pass.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Avoid tests that simply repeat the implementation formula without an independent expected result. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
