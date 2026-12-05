# Exercise 2: worked solution

## Task
Enable the intentional fatal configuration and record the fault location and expected termination.

## Reasoning
Use breakpoints to stop at a relevant boundary, inspect arguments, and follow the first incorrect state.

Native execution cannot validate a physical ST-LINK or OpenOCD session.

## Reference behavior
The safe app prints reading=31000 alarm=1. Fatal injection is opt-in and intentionally terminates the simulator.

## Concrete answer and verification
Pass `-- -DEXTRA_CONF_FILE=fatal.conf` when building the practical app. Run it in an isolated native session and expect k_panic to terminate with a fatal report. A successful nonzero fatal result is the intended observation.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Native execution cannot validate a physical ST-LINK or OpenOCD session. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
