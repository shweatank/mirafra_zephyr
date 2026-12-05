# Exercise 1: worked solution

## Task
Change the persistent TX message and observe completion before reuse.

## Reasoning
Keep a TX buffer valid and unchanged until completion or abort reports how much transferred.

Do not enable competing interrupt and asynchronous ownership on one peripheral.

## Reference behavior
TX completion precedes buffer reuse. RX reports valid ranges and returns storage on buffer release.

## Concrete answer and verification
Change the persistent TX string, start the transfer and wait for TX_DONE or TX_ABORTED before editing it again. A pointer to a returned local array is invalid.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Do not enable competing interrupt and asynchronous ownership on one peripheral. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
