# Exercise 3: worked solution

## Task
The callback sleeps for 50 ms. Replace that operation with delayable work.

## Reasoning
A GPIO callback runs in interrupt context. Submit work to debounce and process the event.

The STM32F407 board aliases map led0 to PD12 and sw0 to PA0 in the pinned source.

## Reference behavior
PD12 blinks. A debounced PA0 press produces one accepted event after the input settles.

## Concrete answer and verification
In the callback call k_work_reschedule on persistent delayable work. In its handler read the settled pin and decide whether to accept the press. Never call k_msleep in the ISR.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
The STM32F407 board aliases map led0 to PD12 and sw0 to PA0 in the pinned source. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
