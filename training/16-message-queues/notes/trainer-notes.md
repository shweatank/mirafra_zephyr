# Message queues and backpressure: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Message queues and backpressure



- Open with the embedded problem: A producer creates readings faster than a worker processes them.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward a message queue copies fixed-size records between execution contexts through a bounded buffer.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. A message queue copies fixed-size records between execution contexts through a bounded buffer.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 16-message-queues. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A producer creates readings faster than a worker processes them.
- Use the subsequent example as evidence for one behavior at a time. An ISR put must use K_NO_WAIT.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Message queues copy fixed-size records, so the sender's stack record can be reused after a successful put. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- k_msgq_put copies one record. k_msgq_get copies a record into consumer storage. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 6: Copy one fixed-size record

One concept at a time

- Message queues copy fixed-size records, so the sender's stack record can be reused after a successful put.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. It copies the pointer field only. The pointed-to data still needs a valid lifetime and ownership rule.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 7: A copied pointer still needs storage

One concept at a time

- Copy queues isolate small values; pointer queues avoid large copies but transfer lifetime responsibility.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A successful put transfers a copy. A failed put does not place the record in the queue.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 8: Bound capacity and waiting

One concept at a time

- A full queue is a design event; count dropped records or apply bounded blocking instead of silently losing state.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- An ISR put must use K_NO_WAIT.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 9: Sequences expose missing data

One concept at a time

- Separate acquisition from processing so slow consumers do not run in the acquisition context.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A successful put transfers a copy. A failed put does not place the record in the queue.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 16

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- k_msgq_put copies one record. k_msgq_get copies a record into consumer storage.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. Consumers receive accepted records. Slowing the worker causes reported overload or sequence gaps.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 32

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Use a finite capacity and choose a timeout or overflow rule. Count rejected records.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. Consumers receive accepted records. Slowing the worker causes reported overload or sequence gaps.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Copy queues isolate small values; pointer queues avoid large copies but transfer lifetime responsibility.
- The queue copies pointer values as bytes. It does not copy the object behind a pointer.
- Pause at the first operation that can fail. Ask what remains valid if it fails. A successful put transfers a copy. A failed put does not place the record in the queue.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- A full queue is a design event; count dropped records or apply bounded blocking instead of silently losing state.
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

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. Consumers receive accepted records. Slowing the worker causes reported overload or sequence gaps.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Replace a short-lived buffer pointer with an inline byte array in the queue record, or allocate an item from a bounded pool and transfer ownership until the consumer returns it. k_msgq only copies the struct bytes.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change queue capacity from four to two. Preserve the producer timeout, then compare accepted sequence numbers and rejected puts. The exact interleaving is target-dependent.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The overload reference increases worker delay to 200 ms. Existing sequence numbers expose skipped records, and the atomic drop counter accounts for rejected puts.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Replace a short-lived buffer pointer with an inline byte array in the queue record, or allocate an item from a bounded pool and transfer ownership until the consumer returns it. k_msgq only copies the struct bytes.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. It copies the pointer field only. The pointed-to data still needs a valid lifetime and ownership rule.
- Follow-up: Replace a short-lived buffer pointer with an inline byte array in the queue record, or allocate an item from a bounded pool and transfer ownership until the consumer returns it. k_msgq only copies the struct bytes.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. It copies the pointer field only. The pointed-to data still needs a valid lifetime and ownership rule.
- Sequence numbers reveal missing data. Timestamps help separate acquisition time from worker delay. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst
