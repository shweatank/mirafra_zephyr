# Exercise 2: worked solution

## Task
Build the same example in two separate output folders and compare .config.

## Reasoning
Pin Zephyr to v4.2.0. west update fetches the module revisions selected by its manifest.

Record west list and the toolchain version before comparing results.

## Reference behavior
Both build folders contain their own .config and zephyr.dts. Revisions match the captured environment.

## Concrete answer and verification
Build with two distinct `-d` directories, then run `diff -u build/first/zephyr/.config build/second/zephyr/.config`. If the inputs and targets match, configuration should agree. Absolute metadata paths can differ in other artifacts.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Record west list and the toolchain version before comparing results. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
