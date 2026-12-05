# Exercise 3: worked solution

## Task
Explain an undefined device symbol by checking node status, driver configuration and linked source.

## Reasoning
zephyr.dts shows resolved hardware. .config shows resolved software features.

A stale build folder can hide a configuration change. Use a pristine build when required.

## Reference behavior
The final hardware and software files agree with their source inputs. The ELF contains the application symbols.

## Concrete answer and verification
Check node status in zephyr.dts, compatible-to-driver matching, driver CONFIG values in .config, and driver source selection in CMake. DEVICE_DT_GET cannot create an object whose driver was never linked.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A stale build folder can hide a configuration change. Use a pristine build when required. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
