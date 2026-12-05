# Exercise 1: worked solution

## Task
Change the stored value, reboot the same target, and verify it loads.

## Reasoning
Flash has erase and write constraints. Use the driver-reported geometry and keep partition ownership clear.

The native examples use a simulated flash partition. Persistence across processes depends on the simulator backing-file configuration.

## Reference behavior
NVS increments its stored count on each run with the same backing file. Settings first saves 31000 and later loads it.

## Concrete answer and verification
Run the NVS executable twice with `-flash=/absolute/path/to/lab-flash.bin`. The second stored count should be one larger. Use an isolated file for this app, and keep it out of Git.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
The native examples use a simulated flash partition. Persistence across processes depends on the simulator backing-file configuration. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
