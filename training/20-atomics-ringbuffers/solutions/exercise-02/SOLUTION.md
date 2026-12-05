# Exercise 2: worked solution

## Task
Feed one valid frame in differently sized fragments and verify the same decoded value.

## Reasoning
A parser retains state across chunks and validates length before writing into its destination.

volatile alone does not publish a buffer safely to another CPU or device.

## Reference behavior
The minimal stream accepts a bounded prefix. The practical parser decodes fragmented frames safely.

## Concrete answer and verification
The practical reference keeps parser state and accepts one byte at a time. Test two-byte and mixed-size chunks while preserving the same frame contents and checksum.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
volatile alone does not publish a buffer safely to another CPU or device. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
