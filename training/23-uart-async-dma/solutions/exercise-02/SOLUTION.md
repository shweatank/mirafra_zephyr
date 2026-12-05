# Exercise 2: worked solution

## Task
Stress the RX consumer and account for dropped copied chunks.

## Reasoning
UART_RX_RDY identifies an offset and length. Several ready events can refer to one driver-owned buffer.

A receive timeout can report a partial range without releasing the whole buffer.

## Reference behavior
TX completion precedes buffer reuse. RX reports valid ranges and returns storage on buffer release.

## Concrete answer and verification
Slow the copied-chunk consumer and check the existing dropped and errors counters. A rejected queue put drops its copied chunk, while the DMA buffer remains owned by the driver until release.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A receive timeout can report a partial range without releasing the whole buffer. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
