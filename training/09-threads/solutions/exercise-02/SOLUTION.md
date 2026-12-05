# Exercise 2: worked solution

## Task
Delay dynamic thread startup, join it, and verify the result is still 42.

## Reasoning
K_THREAD_DEFINE creates a static thread. k_thread_create starts a thread from supplied objects and stack storage.

A larger stack may hide a problem without identifying the worst-case call path.

## Reference behavior
The static app prints worker and main messages. The dynamic app joins its worker and prints result=42.

## Concrete answer and verification
Create the dynamic worker with K_MSEC(100), retain input=21 until join completes, and then check result=42. The parameter storage remains alive throughout execution.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A larger stack may hide a problem without identifying the worst-case call path. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
