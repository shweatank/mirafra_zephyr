# Mutexes, races and deadlocks: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Mutexes, races and deadlocks



- Open with the embedded problem: Two threads update the same object and occasionally lose an update.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward a mutex gives one thread ownership of a protected resource until that owner unlocks it.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. A mutex gives one thread ownership of a protected resource until that owner unlocks it.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 14-mutexes. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. Two threads update the same object and occasionally lose an update.
- Use the subsequent example as evidence for one behavior at a time. A mutex cannot be taken in an ISR.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- A mutex has an owner and is intended for thread context; unlock from the owning thread. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- A read-modify-write expression such as counter++ contains multiple operations. Concurrent threads need a synchronization rule. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 6: Shared updates need synchronization

One concept at a time

- A mutex has an owner and is intended for thread context; unlock from the owning thread.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. It helps a mutex owner run when higher-priority threads wait. Circular lock dependencies still need a separate design rule.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 7: The mutex owner

One concept at a time

- Priority inheritance can boost a mutex owner blocked by a higher-priority waiter; it does not remove all blocking hazards.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- volatile does not make a shared increment atomic or establish a complete synchronization protocol.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 8: Priority inheritance

One concept at a time

- Spinlocks protect short nonblocking sections across CPUs; local interrupt locking alone does not serialize another CPU.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A mutex cannot be taken in an ISR.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 9: Lock order prevents cycles

One concept at a time

- Choose one global lock order and handle timeout failures; bounded waits are not automatically deadlock-free.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- volatile does not make a shared increment atomic or establish a complete synchronization protocol.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 8

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- A read-modify-write expression such as counter++ contains multiple operations. Concurrent threads need a synchronization rule.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal threshold is 31000. The practical protected counter reaches 2000 after both workers finish.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 10

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Priority inheritance can temporarily raise the owner priority when a more urgent thread waits. It does not prevent every timing problem.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal threshold is 31000. The practical protected counter reaches 2000 after both workers finish.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Priority inheritance can boost a mutex owner blocked by a higher-priority waiter; it does not remove all blocking hazards.
- The thread that locks the mutex owns it. Unlock from the owner and keep the protected section bounded.
- Pause at the first operation that can fail. Ask what remains valid if it fails. volatile does not make a shared increment atomic or establish a complete synchronization protocol.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Spinlocks protect short nonblocking sections across CPUs; local interrupt locking alone does not serialize another CPU.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The minimal threshold is 31000. The practical protected counter reaches 2000 after both workers finish.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Thread A holding lock1 while waiting for lock2 and B holding lock2 while waiting for lock1 creates a cycle. Require both paths to acquire lock1 then lock2, and release in reverse order.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change the threshold increment from 1000 to 2000. The protected result becomes 32000.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The solution adds mirrored_counter and increments it under the same mutex as counter. After both workers signal completion, both values are 2000. The invariant holds at every unlock boundary.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Thread A holding lock1 while waiting for lock2 and B holding lock2 while waiting for lock1 creates a cycle. Require both paths to acquire lock1 then lock2, and release in reverse order.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. It helps a mutex owner run when higher-priority threads wait. Circular lock dependencies still need a separate design rule.
- Follow-up: Thread A holding lock1 while waiting for lock2 and B holding lock2 while waiting for lock1 creates a cycle. Require both paths to acquire lock1 then lock2, and release in reverse order.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. It helps a mutex owner run when higher-priority threads wait. Circular lock dependencies still need a separate design rule.
- Use a consistent global order when acquiring multiple locks. Deadlock can occur when threads wait in a cycle. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst
