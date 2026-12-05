# Exercise 2: worked solution

## Task
Reduce queue capacity, slow the consumer, and count rejected ISR puts.

## Reasoning
An ISR cannot wait for a mutex or sleep. Use ISR-safe operations and K_NO_WAIT where required.

Copy a small event record or transfer a buffer with an explicit lifetime.

## Reference behavior
Context output distinguishes the timer ISR and a thread. The queue example reports copied records and dropped puts.

## Concrete answer and verification
The reference changes the queue to two entries and introduces a 100 ms worker delay. ISR puts keep K_NO_WAIT and increment the atomic drop count on failure.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Copy a small event record or transfer a buffer with an explicit lifetime. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
