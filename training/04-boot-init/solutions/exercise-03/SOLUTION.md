# Exercise 3: worked solution

## Task
Explain why k_msleep in a PRE_KERNEL callback is invalid. Replace it with a later thread operation.

## Reasoning
POST_KERNEL and APPLICATION initialization occur later. Priority numbers order entries within an initialization level.

Adding a delay does not repair an invalid initialization dependency.

## Reference behavior
The minimal app prints init markers 12PQA before main. The practical app starts after initialization.

## Concrete answer and verification
Keep PRE_KERNEL preparation nonblocking. Store a flag or small state there, and perform delayed work in APPLICATION initialization or a thread after kernel services are available.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Adding a delay does not repair an invalid initialization dependency. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
