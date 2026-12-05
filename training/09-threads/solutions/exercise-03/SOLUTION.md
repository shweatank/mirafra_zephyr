# Exercise 3: worked solution

## Task
Explain the failure caused by reusing one live thread stack for a second worker. Design separate storage.

## Reasoning
Use Zephyr stack macros. Stack storage and the thread object must outlive the running thread.

A larger stack may hide a problem without identifying the worst-case call path.

## Reference behavior
The static app prints worker and main messages. The dynamic app joins its worker and prints result=42.

## Concrete answer and verification
Allocate separate K_THREAD_STACK_DEFINE and struct k_thread objects for simultaneously active workers. Alternatively join and prove termination before reusing storage.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A larger stack may hide a problem without identifying the worst-case call path. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
