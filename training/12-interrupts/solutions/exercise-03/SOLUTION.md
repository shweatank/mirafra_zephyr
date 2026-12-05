# Exercise 3: worked solution

## Task
Replace a blocking ISR operation with a nonblocking handoff. Define what happens when the queue fills.

## Reasoning
IRQ_CONNECT creates static registration. irq_connect_dynamic is a separate optional API. IRQ_DIRECT_CONNECT selects a direct ISR.

Copy a small event record or transfer a buffer with an explicit lifetime.

## Reference behavior
Context output distinguishes the timer ISR and a thread. The queue example reports copied records and dropped puts.

## Concrete answer and verification
In the ISR copy a small event to k_msgq with K_NO_WAIT or give a semaphore. A thread performs the blocking operation. Define a drop, count or resynchronization policy for overload.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Copy a small event record or transfer a buffer with an explicit lifetime. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
