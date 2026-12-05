# Exercise 1: worked solution

## Task
Change the advertised device name and find it using a BLE client.

## Reasoning
Advertising exposes discovery information. Connecting creates a link but does not automatically enable notifications.

A notification is not an application-level acknowledgement.

## Reference behavior
The client sees the advertised name. After subscribing, it receives four-byte little-endian counter notifications.

## Concrete answer and verification
Change CONFIG_BT_DEVICE_NAME to TechDhaba-Exercise. Scan again and distinguish a cached client name from the current advertising content.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A notification is not an application-level acknowledgement. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
