# Exercise 3: worked solution

## Task
A TCP client prints one recv as a complete message. Implement a fixed-length or length-prefixed receive rule.

## Reasoning
TCP can split or combine application writes. Loop over partial sends and use an explicit framing rule when needed.

Treat EOF, timeouts and negative returns as distinct outcomes.

## Reference behavior
UDP and TCP loopback each print match=1 and the expected sent/received byte counts.

## Concrete answer and verification
Accumulate recv results until the agreed length arrives, EOF occurs or a timeout/error terminates the operation. A production variable-length protocol can use a bounded length prefix.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Treat EOF, timeouts and negative returns as distinct outcomes. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
