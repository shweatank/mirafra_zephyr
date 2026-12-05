# Exercise 2: worked solution

## Task
Follow the supplied STM32F407 signed-image workflow and record the health-confirmation result.

## Reasoning
Image slots, trailers and update mode must match the board flash layout and selected MCUboot configuration.

Use disposable local workshop keys. Keep private signing keys outside Git.

## Reference behavior
The application prints its health decision and confirmation return code. This alone does not demonstrate an update or rollback.

## Concrete answer and verification
Use the STM32F407 workflow in WORKFLOW.md with the MCUboot module and Arm toolchain installed. Record the boot log, resolved slot layout, signed artifact and confirmation result. A compiled signed image is not a physical boot test.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Use disposable local workshop keys. Keep private signing keys outside Git. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
