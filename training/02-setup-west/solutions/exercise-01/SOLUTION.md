# Exercise 1: worked solution

## Task
Record Python, west, compiler, and Zephyr revisions in environment.txt.

## Reasoning
A Python virtual environment keeps the workshop tools separate from other Python projects.

A successful compile does not prove the probe or wiring works.

## Reference behavior
Both build folders contain their own .config and zephyr.dts. Revisions match the captured environment.

## Concrete answer and verification
Run `python --version`, `west --version`, `west topdir`, `west list`, `git -C "$ZEPHYR_BASE" rev-parse HEAD` and the selected compiler --version. Save actual command output, not the versions printed in this guide.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A successful compile does not prove the probe or wiring works. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
