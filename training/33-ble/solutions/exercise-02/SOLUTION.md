# Exercise 2: worked solution

## Task
Enable CCC notifications and decode the four-byte little-endian counter.

## Reasoning
A GATT service groups related characteristics. A characteristic declares properties and access permissions.

Do not assume connection automatically restarts advertising after a disconnect. Implement and test recovery.

## Reference behavior
The client sees the advertised name. After subscribing, it receives four-byte little-endian counter notifications.

## Concrete answer and verification
Enable the CCC notification setting on the counter characteristic. Decode exactly four bytes in little-endian order. Handle notify errors before subscription as normal expected state.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Do not assume connection automatically restarts advertising after a disconnect. Implement and test recovery. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
