# Exercise 3: worked solution

## Task
Remove the loopback wire and explain why received bytes no longer prove the transmitted payload.

## Reasoning
Keep chip select asserted for the transaction length required by the device. Check controller support for advanced CS behavior.

Check pin conflicts, including the board ADC pin configuration, before wiring.

## Reference behavior
The wired PC3-PC2 loopback returns match=1. The practical app reports the first mismatched byte if comparison fails.

## Concrete answer and verification
An open MISO can float or hold a level. The TX completion only proves the controller shifted data. Restore the verified loopback or use a real peripheral protocol and independent device response.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Check pin conflicts, including the board ADC pin configuration, before wiring. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
