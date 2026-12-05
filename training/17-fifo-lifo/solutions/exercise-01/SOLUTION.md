# Exercise 1: worked solution

## Task
Compare FIFO removal order with a separate LIFO instance.

## Reasoning
An intrusive FIFO item reserves its first word for kernel linkage and satisfies the alignment requirement.

Do not enqueue an item twice while it is still linked.

## Reference behavior
The FIFO yields values in insertion order. The practical pipeline returns all allocated blocks to the slab.

## Concrete answer and verification
The solution uses a separate LIFO and separate items, preserving FIFO order 10,11,12 and demonstrating LIFO order 12,11,10.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Do not enqueue an item twice while it is still linked. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
