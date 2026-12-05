# Exercise 2: worked solution

## Task
Record raw edges and accepted debounced presses as separate counts.

## Reasoning
Configure the pin before use. _dt helpers apply the declared active polarity.

The STM32F407 board aliases map led0 to PD12 and sw0 to PA0 in the pinned source.

## Reference behavior
PD12 blinks. A debounced PA0 press produces one accepted event after the input settles.

## Concrete answer and verification
Maintain one ISR-safe raw-edge counter and one worker-owned accepted-press counter. A stable quiet interval produces one accepted event. Record both counts after several presses.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
The STM32F407 board aliases map led0 to PD12 and sw0 to PA0 in the pinned source. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
