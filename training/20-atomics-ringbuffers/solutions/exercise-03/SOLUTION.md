# Exercise 3: worked solution

## Task
An oversized length corrupts the parser buffer. Add a bounds check and prove the rejection path.

## Reasoning
A single producer and single consumer have a special ownership pattern. Multiple producers or consumers need added synchronization.

volatile alone does not publish a buffer safely to another CPU or device.

## Reference behavior
The minimal stream accepts a bounded prefix. The practical parser decodes fragmented frames safely.

## Concrete answer and verification
Reject a length above sizeof(parser.payload) before writing payload bytes. Reset or resynchronize parser state on rejection. The preserved td_parser implementation contains the bounds and checksum checks.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
volatile alone does not publish a buffer safely to another CPU or device. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
