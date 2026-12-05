# Threads, stacks and lifecycle: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Threads, stacks and lifecycle



- Open with the embedded problem: A long sensor operation prevents the application from answering another request.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward a thread is an execution path with its own stack and scheduling state.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. A thread is an execution path with its own stack and scheduling state.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 09-threads. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A long sensor operation prevents the application from answering another request.
- Use the subsequent example as evidence for one behavior at a time. Do not pass a pointer to a short-lived local object to a worker that may outlive it.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Ready means eligible to execute; blocked means waiting on a timeout or object; running means selected on a CPU. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- A ready thread can run. A blocked thread waits for a condition or timeout. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 6: Ready, running and blocked

One concept at a time

- Ready means eligible to execute; blocked means waiting on a timeout or object; running means selected on a CPU.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Only if the data has a suitable lifetime. Automatic stack data becomes invalid after its scope ends.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 7: Static and dynamic threads

One concept at a time

- Static and dynamic thread creation both require an entry, stack and scheduling policy.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A larger stack may hide a problem without identifying the worst-case call path.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 8: Stack and object lifetime

One concept at a time

- Use the kernel stack macros so architecture-specific alignment and guard requirements are honored.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Do not pass a pointer to a short-lived local object to a worker that may outlive it.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 9: Join before reusing storage

One concept at a time

- Yield offers execution to eligible peers; sleep blocks for time; abort terminates a thread and requires resource cleanup planning.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A larger stack may hide a problem without identifying the worst-case call path.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 11

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- A ready thread can run. A blocked thread waits for a condition or timeout.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The static app prints worker and main messages. The dynamic app joins its worker and prints result=42.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 14

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Use Zephyr stack macros. Stack storage and the thread object must outlive the running thread.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The static app prints worker and main messages. The dynamic app joins its worker and prints result=42.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Static and dynamic thread creation both require an entry, stack and scheduling policy.
- K_THREAD_DEFINE creates a static thread. k_thread_create starts a thread from supplied objects and stack storage.
- Pause at the first operation that can fail. Ask what remains valid if it fails. A larger stack may hide a problem without identifying the worst-case call path.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Use the kernel stack macros so architecture-specific alignment and guard requirements are honored.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The static app prints worker and main messages. The dynamic app joins its worker and prints result=42.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Allocate separate K_THREAD_STACK_DEFINE and struct k_thread objects for simultaneously active workers. Alternatively join and prove termination before reusing storage.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change the worker sleep from 200 ms to 100 ms. Keep main at 400 ms. Compare worker/main output counts and explain the new ready times.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Create the dynamic worker with K_MSEC(100), retain input=21 until join completes, and then check result=42. The parameter storage remains alive throughout execution.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Allocate separate K_THREAD_STACK_DEFINE and struct k_thread objects for simultaneously active workers. Alternatively join and prove termination before reusing storage.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: Only if the data has a suitable lifetime. Automatic stack data becomes invalid after its scope ends.
- Follow-up: Allocate separate K_THREAD_STACK_DEFINE and struct k_thread objects for simultaneously active workers. Alternatively join and prove termination before reusing storage.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. Only if the data has a suitable lifetime. Automatic stack data becomes invalid after its scope ends.
- Join a worker before reusing its result, stack, or parameter storage. Returning from a thread entry ends that thread. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst
