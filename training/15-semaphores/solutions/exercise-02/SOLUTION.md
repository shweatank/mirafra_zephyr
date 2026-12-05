# Exercise 2: worked solution

## Task
Count accepted timer notifications and compare the count with expiry attempts.

## Reasoning
A counting semaphore can represent multiple available resources or pending notifications up to its limit.

Choose and document what a saturated count means for the product.

## Reference behavior
With limit one, the second nonblocking take fails. Timer notifications wake the practical worker.

## Concrete answer and verification
Count timer expiry attempts separately from successful takes. A saturated binary semaphore does not retain multiplicity. Increase the count limit only after choosing a bounded maximum and overflow policy.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Choose and document what a saturated count means for the product. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
