# Exercise 2: worked solution

## Task
Increase the TCP payload and verify the exact returned byte count using receive loops.

## Reasoning
UDP preserves datagram boundaries, subject to receive-buffer limits and possible loss.

Treat EOF, timeouts and negative returns as distinct outcomes.

## Reference behavior
UDP and TCP loopback each print match=1 and the expected sent/received byte counts.

## Concrete answer and verification
The TCP solution increases the payload beyond the server buffer. Its send and receive loops handle partial progress until the known fixed payload length completes. This lab uses a fixed-length framing agreement.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Treat EOF, timeouts and negative returns as distinct outcomes. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
