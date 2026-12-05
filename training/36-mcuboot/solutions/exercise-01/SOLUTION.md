# Exercise 1: worked solution

## Task
Inspect the sysbuild image list and identify the bootloader and application.

## Reasoning
Signing authenticates an image according to the bootloader policy. Transport moves bytes to an update slot.

Factory flashing a bootloader and app does not prove OTA transfer or rollback.

## Reference behavior
The application prints its health decision and confirmation return code. This alone does not demonstrate an update or rollback.

## Concrete answer and verification
After sysbuild, inspect domains.yaml and the image-specific configurations. Identify which image verifies signatures and which image contains application main.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Factory flashing a bootloader and app does not prove OTA transfer or rollback. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
