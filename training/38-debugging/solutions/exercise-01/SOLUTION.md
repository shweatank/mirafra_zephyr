# Exercise 1: worked solution

## Task
Set a breakpoint on the named policy function and inspect its input.

## Reasoning
Keep the matching ELF and build configuration. Symbols from a different image can mislead the investigation.

A reset may come from a watchdog, software request, power loss or fault. Collect reset-cause evidence.

## Reference behavior
The safe app prints reading=31000 alarm=1. Fatal injection is opt-in and intentionally terminates the simulator.

## Concrete answer and verification
Run the native ELF/executable under a compatible GDB, break at policy_input, inspect reading=31000 and the call stack. On STM32 use west debug with the matching probe and ELF.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A reset may come from a watchdog, software request, power loss or fault. Collect reset-cause evidence. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
