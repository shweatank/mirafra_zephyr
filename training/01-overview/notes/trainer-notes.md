# Zephyr and project structure: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Zephyr and project structure



- Open with the embedded problem: A sensor must take readings while a user interface stays responsive.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward zephyr combines a small operating-system kernel, hardware drivers, and optional services in one firmware image.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. Zephyr combines a small operating-system kernel, hardware drivers, and optional services in one firmware image.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 01-overview. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A sensor must take readings while a user interface stays responsive.
- Use the subsequent example as evidence for one behavior at a time. Returning from main ends that thread. Other threads and interrupts may continue.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Zephyr combines a small RTOS kernel with device drivers and optional services for resource-constrained products. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- The application contains product rules. The kernel decides which ready thread runs. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 6: Application and kernel

One concept at a time

- Zephyr combines a small RTOS kernel with device drivers and optional services for resource-constrained products.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. The main thread ends, while other runnable threads and interrupts can continue.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 7: Hardware drivers

One concept at a time

- Bare metal provides direct control; an RTOS adds scheduling; Linux adds a different process and virtual-memory environment.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A vendor SDK release and an upstream Zephyr release can contain different changes.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 8: The project files

One concept at a time

- Applications call services and drivers; the scheduler chooses ready threads underneath those calls.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Returning from main ends that thread. Other threads and interrupts may continue.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 9: One linked firmware

One concept at a time

- Keep policy in application modules and electrical behavior behind drivers; middleware is optional build content.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A vendor SDK release and an upstream Zephyr release can contain different changes.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 3

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- The application contains product rules. The kernel decides which ready thread runs.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal app prints five heartbeats. The practical app interleaves main and worker output.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 12

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- CMakeLists.txt selects source files. prj.conf requests software features. An overlay changes the hardware description.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal app prints five heartbeats. The practical app interleaves main and worker output.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Bare metal provides direct control; an RTOS adds scheduling; Linux adds a different process and virtual-memory environment.
- A driver converts an API request into hardware operations. A subsystem adds a reusable service.
- Pause at the first operation that can fail. Ask what remains valid if it fails. A vendor SDK release and an upstream Zephyr release can contain different changes.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Applications call services and drivers; the scheduler chooses ready threads underneath those calls.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The minimal app prints five heartbeats. The practical app interleaves main and worker output.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- main and worker each own an independent thread lifecycle. Returning from main ends main only. The static worker retains its own stack and remains eligible until its entry returns.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Replace the heartbeat label with `training heartbeat`. Rebuild and identify the src/main.c object in verbose output. The link stage also reruns.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The static worker prints worker messages and main prints main messages. The changed reference names both roles. Output order depends on readiness, priority and wake time, so compare counts and identity rather than demanding one interleaving.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: main and worker each own an independent thread lifecycle. Returning from main ends main only. The static worker retains its own stack and remains eligible until its entry returns.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. The main thread ends, while other runnable threads and interrupts can continue.
- Follow-up: main and worker each own an independent thread lifecycle. Returning from main ends main only. The static worker retains its own stack and remains eligible until its entry returns.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. The main thread ends, while other runnable threads and interrupts can continue.
- The firmware normally links application and kernel together. Linux process isolation does not appear automatically. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst
