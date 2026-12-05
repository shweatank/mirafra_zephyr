# Exercise 3: worked solution

## Task
Diagnose a build launched outside the intended west workspace. Show how west topdir reveals it.

## Reasoning
Build for one exact board target. Use a different build directory when changing target or configuration.

Record west list and the toolchain version before comparing results.

## Reference behavior
Both build folders contain their own .config and zephyr.dts. Revisions match the captured environment.

## Concrete answer and verification
Run `west topdir` from the application directory. Compare that location with the intended workspace. Set ZEPHYR_BASE explicitly or use the correct initialized workspace and its active virtual environment.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Record west list and the toolchain version before comparing results. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
