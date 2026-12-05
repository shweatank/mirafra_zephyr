# Exercise 1: worked solution

## Task
Exhaust the slab, free one block, and allocate it again.

## Reasoning
Check every allocation result. Bounded pools make maximum outstanding objects visible.

A free pointer must belong to the correct allocator.

## Reference behavior
Two slab allocations fit, the next fails, and a released block can be reused. Pool ownership stays balanced.

## Concrete answer and verification
After freeing the first slab block, allocate again and check that it succeeds. Clear the old pointer to prevent a duplicate free. The solution supplies this exact sequence.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A free pointer must belong to the correct allocator. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
