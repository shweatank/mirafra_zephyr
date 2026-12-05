# Exercise 2: worked solution

## Task
Slow the worker and report sequence gaps alongside the drop counter.

## Reasoning
The queue copies pointer values as bytes. It does not copy the object behind a pointer.

A successful put transfers a copy. A failed put does not place the record in the queue.

## Reference behavior
Consumers receive accepted records. Slowing the worker causes reported overload or sequence gaps.

## Concrete answer and verification
The overload reference increases worker delay to 200 ms. Existing sequence numbers expose skipped records, and the atomic drop counter accounts for rejected puts.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A successful put transfers a copy. A failed put does not place the record in the queue. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
