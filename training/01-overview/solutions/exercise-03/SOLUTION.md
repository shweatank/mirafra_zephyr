# Exercise 3: worked solution

## Task
Explain why the worker can continue after main returns. Draw the thread lifecycle.

## Reasoning
CMakeLists.txt selects source files. prj.conf requests software features. An overlay changes the hardware description.

A vendor SDK release and an upstream Zephyr release can contain different changes.

## Reference behavior
The minimal app prints five heartbeats. The practical app interleaves main and worker output.

## Concrete answer and verification
main and worker each own an independent thread lifecycle. Returning from main ends main only. The static worker retains its own stack and remains eligible until its entry returns.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
A vendor SDK release and an upstream Zephyr release can contain different changes. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
