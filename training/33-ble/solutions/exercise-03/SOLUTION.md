# Exercise 3: worked solution

## Task
The link connects but no notifications arrive. Check CCC, characteristic properties and return codes.

## Reasoning
The client enables notifications through the CCC descriptor. Pairing and encryption require their own configured policy.

Do not assume connection automatically restarts advertising after a disconnect. Implement and test recovery.

## Reference behavior
The client sees the advertised name. After subscribing, it receives four-byte little-endian counter notifications.

## Concrete answer and verification
Inspect characteristic properties, CCC writes, client subscription status and bt_gatt_notify return. Connection alone does not subscribe or confirm application receipt.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Do not assume connection automatically restarts advertising after a disconnect. Implement and test recovery. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
