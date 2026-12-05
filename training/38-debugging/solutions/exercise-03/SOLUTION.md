# Exercise 3: worked solution

## Task
A backtrace uses the wrong ELF. Match the image identity and rebuild the symbol lookup.

## Reasoning
For a fault, record PC, LR, stack pointer and architecture fault registers before guessing at the cause.

Native execution cannot validate a physical ST-LINK or OpenOCD session.

## Reference behavior
The safe app prints reading=31000 alarm=1. Fatal injection is opt-in and intentionally terminates the simulator.

## Concrete answer and verification
Match the failing image build identity to its ELF before symbolization. Preserve PC/LR/SP and architecture fault status. Reproduce the first incorrect operation instead of interpreting an unrelated symbol map.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Native execution cannot validate a physical ST-LINK or OpenOCD session. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
