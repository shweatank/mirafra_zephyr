# Exercise 3: worked solution

## Task
A binary semaphore loses repeated edges. Replace the representation with an event queue or explicit counter.

## Reasoning
A semaphore has no mutex-style owner. A producer can give it and a different thread can take it.

Choose and document what a saturated count means for the product.

## Reference behavior
With limit one, the second nonblocking take fails. Timer notifications wake the practical worker.

## Concrete answer and verification
If edges carry payloads, use a message queue with timestamps and sequence numbers. If only the count matters, use a bounded counting semaphore or atomic counter plus a wake signal.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Choose and document what a saturated count means for the product. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
