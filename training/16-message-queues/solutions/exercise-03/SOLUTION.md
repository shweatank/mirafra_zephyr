# Exercise 3: worked solution

## Task
A queue record contains a pointer to a local buffer. Replace it with copied bytes or a valid ownership transfer.

## Reasoning
Use a finite capacity and choose a timeout or overflow rule. Count rejected records.

A successful put transfers a copy. A failed put does not place the record in the queue.

## Reference behavior
Consumers receive accepted records. Slowing the worker causes reported overload or sequence gaps.

## Concrete answer and verification
Replace a short-lived buffer pointer with an inline byte array in the queue record, or allocate an item from a bounded pool and transfer ownership until the consumer returns it. k_msgq only copies the struct bytes.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A successful put transfers a copy. A failed put does not place the record in the queue. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
