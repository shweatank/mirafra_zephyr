# Exercise 1: worked solution

## Task
Find .config, zephyr.dts, autoconf.h and zephyr.elf after a build.

## Reasoning
Configuration resolves Devicetree and Kconfig before compiling the application.

Edit source inputs, then rebuild. Generated files are evidence, not the normal editing location.

## Reference behavior
The final hardware and software files agree with their source inputs. The ELF contains the application symbols.

## Concrete answer and verification
Locate `build/zephyr/.config`, `build/zephyr/zephyr.dts`, `build/zephyr/include/generated/zephyr/autoconf.h`, and `build/zephyr/zephyr.elf`. Match a configured option and node across input and generated output.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Edit source inputs, then rebuild. Generated files are evidence, not the normal editing location. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
