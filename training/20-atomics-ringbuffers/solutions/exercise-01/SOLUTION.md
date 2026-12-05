# Exercise 1: worked solution

## Task
Retry the bytes that the minimal ring buffer could not accept.

## Reasoning
ring_buf_put and ring_buf_get can transfer fewer bytes than requested. Preserve the remaining portion.

A ring buffer is a stream, so read boundaries do not necessarily match message boundaries.

## Reference behavior
The minimal stream accepts a bounded prefix. The practical parser decodes fragmented frames safely.

## Concrete answer and verification
The ring buffer accepts eight of ten bytes. Drain it, then retry the unaccepted two bytes from input+accepted. The solution demonstrates this bounded remainder transfer.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A ring buffer is a stream, so read boundaries do not necessarily match message boundaries. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
