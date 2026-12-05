# Exercise 3: worked solution

## Task
A consumer frees a buffer before a delayed user finishes. Redesign the lifetime or reference ownership.

## Reasoning
Stack measurements describe observed usage under tested paths. Leave headroom for untested paths and interrupt behavior.

A passing native test does not establish an STM32 stack budget.

## Reference behavior
Two slab allocations fit, the next fails, and a released block can be reused. Pool ownership stays balanced.

## Concrete answer and verification
Keep the buffer until its final asynchronous user completes. Transfer exclusive ownership through the queue, or use a reference-counted scheme with one release per owner.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A passing native test does not establish an STM32 stack budget. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
