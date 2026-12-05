# Boot and initialization before main: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Boot and initialization before main



- Open with the embedded problem: A driver touches another device before that device has initialized.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward startup code prepares execution, initializes the kernel and devices, and then calls application main as a thread.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. Startup code prepares execution, initializes the kernel and devices, and then calls application main as a thread.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 04-boot-init. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A driver touches another device before that device has initialized.
- Use the subsequent example as evidence for one behavior at a time. An early callback must not sleep or take a blocking mutex.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Reset startup is architecture-specific; inspect the ELF before choosing a reset breakpoint symbol. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- The reset entry prepares the architecture. Zephyr startup then initializes core services. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 6: From reset to startup

One concept at a time

- Reset startup is architecture-specific; inspect the ELF before choosing a reset breakpoint symbol.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. Initialization priorities order init entries within a level. Thread priorities control scheduling.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 7: Early initialization limits

One concept at a time

- Startup initializes writable data, zero-initialized storage and stack state before normal application code.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Adding a delay does not repair an invalid initialization dependency.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 8: Initialization levels and priorities

One concept at a time

- The main function runs in a kernel thread after initialization, and its return does not terminate other threads.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- An early callback must not sleep or take a blocking mutex.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 9: Init priority and thread priority

One concept at a time

- Initialization levels define what kernel services are available; a smaller priority runs earlier within a level.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Adding a delay does not repair an invalid initialization dependency.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 21

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- The reset entry prepares the architecture. Zephyr startup then initializes core services.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal app prints init markers 12PQA before main. The practical app starts after initialization.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 3

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- POST_KERNEL and APPLICATION initialization occur later. Priority numbers order entries within an initialization level.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal app prints init markers 12PQA before main. The practical app starts after initialization.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Startup initializes writable data, zero-initialized storage and stack state before normal application code.
- PRE_KERNEL levels run before normal kernel services are available. Early code must respect those limits.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Adding a delay does not repair an invalid initialization dependency.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- The main function runs in a kernel thread after initialization, and its return does not terminate other threads.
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

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The minimal app prints init markers 12PQA before main. The practical app starts after initialization.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Keep PRE_KERNEL preparation nonblocking. Store a flag or small state there, and perform delayed work in APPLICATION initialization or a thread after kernel services are available.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Exchange priorities 80 and 81 on the POST_KERNEL markers. The marker sequence becomes 12QPA. Initialization levels still constrain order before and after those entries.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Run `west build -d BUILD_DIRECTORY -t initlevels`. Find the five application init entries and compare their levels and priorities with src/main.c. Other drivers can appear between these entries.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Keep PRE_KERNEL preparation nonblocking. Store a flag or small state there, and perform delayed work in APPLICATION initialization or a thread after kernel services are available.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. Initialization priorities order init entries within a level. Thread priorities control scheduling.
- Follow-up: Keep PRE_KERNEL preparation nonblocking. Store a flag or small state there, and perform delayed work in APPLICATION initialization or a thread after kernel services are available.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. Initialization priorities order init entries within a level. Thread priorities control scheduling.
- Initialization priority and thread priority control different things. Do not compare their numbers as one scale. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst
