# Exercise 2: worked solution

## Task
Compare two supported baud rates and calculate the divisor and estimated error.

## Reasoning
For this driver OVER8 is zero. BRR approximates peripheral clock divided by baud, subject to divisor range and error checks.

For a physical loopback join PA2 to PA3. Use compatible 3.3 V logic and a common ground for an external peer.

## Reference behavior
The echo lab returns input. The PA2-PA3 loopback lab validates its transmitted pattern through the private API.

## Concrete answer and verification
For OVER8=0, BRR approximates PCLK/baud. For an illustrative PCLK=42 MHz and baud=115200, rounding yields 365 and actual baud about 115068.5. Read the real PCLK and enforce the driver error limit before using this result.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
For a physical loopback join PA2 to PA3. Use compatible 3.3 V logic and a common ground for an external peer. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
