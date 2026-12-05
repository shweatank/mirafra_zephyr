# Exercise 2: worked solution

## Task
Track outstanding slab blocks in the FIFO pipeline and prove the final count is zero.

## Reasoning
Release a block exactly once after its final user finishes. Do not free a queued buffer.

A passing native test does not establish an STM32 stack budget.

## Reference behavior
Two slab allocations fit, the next fails, and a released block can be reused. Pool ownership stays balanced.

## Concrete answer and verification
The practical app allocates at most the four slab blocks and returns each after consumption. Wait for the consumer to join and verify k_mem_slab_num_free_get returns four.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A passing native test does not establish an STM32 stack budget. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
