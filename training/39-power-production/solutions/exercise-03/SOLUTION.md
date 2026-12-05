# Exercise 3: worked solution

## Task
The device reports suspended but the rail stays powered. Identify the board control and physical measurement required.

## Reasoning
Verify wake sources and device-resume behavior. A software suspended state does not prove a power rail changed.

Debug probes, console UARTs and board LEDs can affect measured current.

## Reference behavior
The practical runtime-PM device returns 42 and reports suspended after balanced transactions. Physical power remains a board test.

## Concrete answer and verification
Check whether the PM callback actually disables clocks or controls the physical power rail. Measure current with board LEDs, probe and console effects documented. A state flag alone is insufficient.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Debug probes, console UARTs and board LEDs can affect measured current. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
