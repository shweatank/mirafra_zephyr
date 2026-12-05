# Exercise 3: worked solution

## Task
Find the ownership error in enqueueing one item twice. Explain the corrected transfer sequence.

## Reasoning
A memory slab provides a bounded pool. The consumer returns each processed item to that pool.

A pointer to a function-local object can outlive its valid storage.

## Reference behavior
The FIFO yields values in insertion order. The practical pipeline returns all allocated blocks to the slab.

## Concrete answer and verification
A linked item reserves its linkage word for the kernel. Enqueueing it again before removal can corrupt list membership. Wait for ownership to return or allocate a distinct item.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A pointer to a function-local object can outlive its valid storage. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
