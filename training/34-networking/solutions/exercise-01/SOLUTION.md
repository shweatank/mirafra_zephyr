# Exercise 1: worked solution

## Task
Change the UDP payload and verify the received datagram length.

## Reasoning
An IP address identifies an interface endpoint. A port selects the receiving service.

A connected Wi-Fi interface still needs usable IP configuration and routing.

## Reference behavior
UDP and TCP loopback each print match=1 and the expected sent/received byte counts.

## Concrete answer and verification
Change the UDP payload to Exercise and compare the received length with sizeof(payload). The C string terminator is included because this lab transmits sizeof(payload).

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A connected Wi-Fi interface still needs usable IP configuration and routing. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
