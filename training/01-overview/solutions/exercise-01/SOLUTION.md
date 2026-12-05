# Exercise 1: worked solution

## Task
Change the heartbeat text and rebuild. Identify the file that caused recompilation.

## Reasoning
The application contains product rules. The kernel decides which ready thread runs.

Returning from main ends that thread. Other threads and interrupts may continue.

## Reference behavior
The minimal app prints five heartbeats. The practical app interleaves main and worker output.

## Concrete answer and verification
Replace the heartbeat label with `training heartbeat`. Rebuild and identify the src/main.c object in verbose output. The link stage also reruns.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Returning from main ends that thread. Other threads and interrupts may continue. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
