# Exercise 3: worked solution

## Task
The code reuses RX storage after RX_RDY. Move reuse to the release event and explain the difference.

## Reasoning
Supply a spare buffer on UART_RX_BUF_REQUEST. Reuse a receive buffer only after UART_RX_BUF_RELEASED.

A receive timeout can report a partial range without releasing the whole buffer.

## Reference behavior
TX completion precedes buffer reuse. RX reports valid ranges and returns storage on buffer release.

## Concrete answer and verification
RX_RDY reports a range and may occur several times per buffer. Only RX_BUF_RELEASED returns the buffer. The reference pool marks release there and supplies spare buffers on request.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A receive timeout can report a partial range without releasing the whole buffer. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
