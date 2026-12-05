# Exercise 2: worked solution

## Task
Enable compile_commands.json and trace the actual command for src/main.c.

## Reasoning
The compiler processes each translation unit. The linker connects objects and libraries.

A stale build folder can hide a configuration change. Use a pristine build when required.

## Reference behavior
The final hardware and software files agree with their source inputs. The ELF contains the application symbols.

## Concrete answer and verification
Pass `-- -DCMAKE_EXPORT_COMPILE_COMMANDS=ON` to west build. Open build/compile_commands.json, locate src/main.c and reuse that command with preprocessing flags in a private output directory. Preserve its include paths and definitions.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A stale build folder can hide a configuration change. Use a pristine build when required. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
