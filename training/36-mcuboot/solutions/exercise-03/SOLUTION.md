# Exercise 3: worked solution

## Task
A trial image confirms immediately before checking its sensor. Move confirmation after explicit health criteria.

## Reasoning
A test upgrade boots a trial image. Confirm only after the required health checks complete.

Use disposable local workshop keys. Keep private signing keys outside Git.

## Reference behavior
The application prints its health decision and confirmation return code. This alone does not demonstrate an update or rollback.

## Concrete answer and verification
Evaluate mandatory health criteria before calling boot_write_img_confirmed. To observe rollback, first stage a real test upgrade using a compatible update mode and layout. Skipping confirmation in a factory image alone is insufficient.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Use disposable local workshop keys. Keep private signing keys outside Git. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
