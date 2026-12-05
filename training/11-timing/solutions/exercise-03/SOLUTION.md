# Exercise 3: worked solution

## Task
The worker receives fewer notifications than timer expiries. Explain semaphore saturation and choose a counting policy.

## Reasoning
A kernel timer expiry function runs in system clock interrupt context. Signal a worker instead of doing blocking work there.

A binary semaphore can combine several timer notifications into one available token.

## Reference behavior
The one-shot reports one expiry. The absolute-deadline example reports five releases and their observed lateness.

## Concrete answer and verification
The semaphore limit of one coalesces repeated gives. Use a suitably bounded counting semaphore when only the count matters, or message records when each event carries data. Count saturation or rejected records explicitly.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A binary semaphore can combine several timer notifications into one available token. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
