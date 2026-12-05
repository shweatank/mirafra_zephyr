# Interrupts and deferred processing: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Interrupts and deferred processing



- Open with the embedded problem: An interrupt callback performs slow work and delays unrelated interrupts.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward an interrupt temporarily transfers execution to an isr. the isr should acknowledge the event and hand longer work to a thread.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. An interrupt temporarily transfers execution to an ISR. The ISR should acknowledge the event and hand longer work to a thread.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 12-interrupts. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. An interrupt callback performs slow work and delays unrelated interrupts.
- Use the subsequent example as evidence for one behavior at a time. A synthetic timer event demonstrates a handoff, not physical GPIO interrupt latency.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Interrupt routing uses architecture/SoC metadata and a supported controller; do not invent vector numbers. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Mark the execution context of every callback. Timer expiry and work handlers run in different contexts. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 6: Identify callback context

One concept at a time

- Interrupt routing uses architecture/SoC metadata and a supported controller; do not invent vector numbers.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. IRQ_CONNECT is the static registration macro. Dynamic registration uses irq_connect_dynamic when supported and enabled.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 7: ISR operation limits

One concept at a time

- An ISR must finish quickly, cannot sleep and may call only APIs explicitly permitted in interrupt context.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Copy a small event record or transfer a buffer with an explicit lifetime.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 8: Static and dynamic registration

One concept at a time

- Zero-latency IRQs are architecture/configuration-specific and bypass normal kernel masking; treat them as outside normal kernel interaction.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A synthetic timer event demonstrates a handoff, not physical GPIO interrupt latency.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 9: Direct and zero-latency ISRs

One concept at a time

- Higher interrupt urgency and nesting are architecture-dependent; measure worst-case masking and nested execution.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Copy a small event record or transfer a buffer with an explicit lifetime.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 25

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Mark the execution context of every callback. Timer expiry and work handlers run in different contexts.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. Context output distinguishes the timer ISR and a thread. The queue example reports copied records and dropped puts.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 32

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- IRQ_CONNECT creates static registration. irq_connect_dynamic is a separate optional API. IRQ_DIRECT_CONNECT selects a direct ISR.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. Context output distinguishes the timer ISR and a thread. The queue example reports copied records and dropped puts.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- An ISR must finish quickly, cannot sleep and may call only APIs explicitly permitted in interrupt context.
- An ISR cannot wait for a mutex or sleep. Use ISR-safe operations and K_NO_WAIT where required.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Copy a small event record or transfer a buffer with an explicit lifetime.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Zero-latency IRQs are architecture/configuration-specific and bypass normal kernel masking; treat them as outside normal kernel interaction.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. Context output distinguishes the timer ISR and a thread. The queue example reports copied records and dropped puts.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- In the ISR copy a small event to k_msgq with K_NO_WAIT or give a semaphore. A thread performs the blocking operation. Define a drop, count or resynchronization policy for overload.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Timer expiry should report interrupt context, while the work handler reports thread context. Do not interpret a software timer as an external IRQ latency measurement.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The reference changes the queue to two entries and introduces a 100 ms worker delay. ISR puts keep K_NO_WAIT and increment the atomic drop count on failure.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: In the ISR copy a small event to k_msgq with K_NO_WAIT or give a semaphore. A thread performs the blocking operation. Define a drop, count or resynchronization policy for overload.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. IRQ_CONNECT is the static registration macro. Dynamic registration uses irq_connect_dynamic when supported and enabled.
- Follow-up: In the ISR copy a small event to k_msgq with K_NO_WAIT or give a semaphore. A thread performs the blocking operation. Define a drop, count or resynchronization policy for overload.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. IRQ_CONNECT is the static registration macro. Dynamic registration uses irq_connect_dynamic when supported and enabled.
- Zero-latency interrupts have stricter isolation rules. A direct ISR is not automatically a zero-latency interrupt. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst
