# Exercise 2: worked solution

## Task
Use the initlevels build target to locate the application markers among system initialization.

## Reasoning
PRE_KERNEL levels run before normal kernel services are available. Early code must respect those limits.

Adding a delay does not repair an invalid initialization dependency.

## Reference behavior
The minimal app prints init markers 12PQA before main. The practical app starts after initialization.

## Concrete answer and verification
Run `west build -d BUILD_DIRECTORY -t initlevels`. Find the five application init entries and compare their levels and priorities with src/main.c. Other drivers can appear between these entries.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Adding a delay does not repair an invalid initialization dependency. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
