# Exercise 2: worked solution

## Task
Add a sequence field to the slab/FIFO pipeline and check all blocks return.

## Reasoning
After enqueueing, the producer gives up ownership until the consumer returns or releases the item.

A pointer to a function-local object can outlive its valid storage.

## Reference behavior
The FIFO yields values in insertion order. The practical pipeline returns all allocated blocks to the slab.

## Concrete answer and verification
The practical app already has a sequence field. The solution adds a continuity check at the consumer and retains the final free-block count of four. Each allocated item is freed once.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A pointer to a function-local object can outlive its valid storage. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
