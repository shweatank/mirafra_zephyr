# Exercise 1: worked solution

## Task
Enable debug level and compare which messages appear.

## Reasoning
Use a named log module and choose error, warning, information or debug level according to the event.

A missing debug message can mean a compile-time filter removed it.

## Reference behavior
Information, debug and warning messages follow configured filtering. Diagnostics reports counters and stack-query results.

## Concrete answer and verification
CONFIG_LOG_DEFAULT_LEVEL=4 allows debug by default, while the module declares its own debug level. Compare the resolved filters and observe each message. Build-time filtering can remove statements.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A missing debug message can mean a compile-time filter removed it. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
