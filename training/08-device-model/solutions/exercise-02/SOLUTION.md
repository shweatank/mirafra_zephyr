# Exercise 2: worked solution

## Task
Add a checked write operation to the private virtual-device API.

## Reasoning
The API table stores function pointers. The public wrapper dispatches the request to the implementation.

Preserve output values when a read fails and document error codes.

## Reference behavior
The minimal counter starts at 7. The practical app demonstrates independent device values 10 and 100.

## Concrete answer and verification
The practical driver already exposes checked read and write operations. The reference writes 42 to device A and reads device B independently. Trace wrapper, API table, instance data and return code.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Preserve output values when a read fails and document error codes. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
