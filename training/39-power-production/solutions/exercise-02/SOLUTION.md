# Exercise 2: worked solution

## Task
Inject a failed read into the runtime-PM example and verify get/put balance.

## Reasoning
Runtime PM balances device get and put operations around activity. Propagate failures while keeping usage counts balanced.

Debug probes, console UARTs and board LEDs can affect measured current.

## Reference behavior
The practical runtime-PM device returns 42 and reports suspended after balanced transactions. Physical power remains a board test.

## Concrete answer and verification
Exercise the device get/read/put path with an injected read failure. Verify every successful get has a matching put and that the final software PM state returns to suspended.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Debug probes, console UARTs and board LEDs can affect measured current. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
