# Exercise 1: worked solution

## Task
Swap the two POST_KERNEL priorities and predict the marker string.

## Reasoning
The reset entry prepares the architecture. Zephyr startup then initializes core services.

An early callback must not sleep or take a blocking mutex.

## Reference behavior
The minimal app prints init markers 12PQA before main. The practical app starts after initialization.

## Concrete answer and verification
Exchange priorities 80 and 81 on the POST_KERNEL markers. The marker sequence becomes 12QPA. Initialization levels still constrain order before and after those entries.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
An early callback must not sleep or take a blocking mutex. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
