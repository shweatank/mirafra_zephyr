# FIFO, LIFO and buffer ownership: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: FIFO, LIFO and buffer ownership



- Open with the embedded problem: A pipeline needs to pass larger buffers without copying all their bytes.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward a fifo or lifo passes item pointers. fifo removes the oldest item, while lifo removes the most recently added item.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. A FIFO or LIFO passes item pointers. FIFO removes the oldest item, while LIFO removes the most recently added item.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 17-fifo-lifo. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A pipeline needs to pass larger buffers without copying all their bytes.
- Use the subsequent example as evidence for one behavior at a time. Do not enqueue an item twice while it is still linked.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- FIFO/LIFO APIs transfer pointers; a queued item's first word is reserved for the kernel link and its lifetime must outlast queuing. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- An intrusive FIFO item reserves its first word for kernel linkage and satisfies the alignment requirement. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 6: The reserved linkage word

One concept at a time

- FIFO/LIFO APIs transfer pointers; a queued item's first word is reserved for the kernel link and its lifetime must outlast queuing.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- After the consumer has finished and the ownership protocol returns the item. Merely completing k_fifo_put does not return ownership.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 7: Transfer ownership

One concept at a time

- Pointer transfer needs a clear allocation, consumption and release owner; copying and lifetime are separate concerns.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A pointer to a function-local object can outlive its valid storage.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 8: Return blocks to a pool

One concept at a time

- Copy queues isolate small values; pointer queues avoid large copies but transfer lifetime responsibility.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Do not enqueue an item twice while it is still linked.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 9: One intrusive queue per item

One concept at a time

- A full queue is a design event; count dropped records or apply bounded blocking instead of silently losing state.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A pointer to a function-local object can outlive its valid storage.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 6

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- An intrusive FIFO item reserves its first word for kernel linkage and satisfies the alignment requirement.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The FIFO yields values in insertion order. The practical pipeline returns all allocated blocks to the slab.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 22

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- A memory slab provides a bounded pool. The consumer returns each processed item to that pool.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The FIFO yields values in insertion order. The practical pipeline returns all allocated blocks to the slab.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Pointer transfer needs a clear allocation, consumption and release owner; copying and lifetime are separate concerns.
- After enqueueing, the producer gives up ownership until the consumer returns or releases the item.
- Pause at the first operation that can fail. Ask what remains valid if it fails. A pointer to a function-local object can outlive its valid storage.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Copy queues isolate small values; pointer queues avoid large copies but transfer lifetime responsibility.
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

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The FIFO yields values in insertion order. The practical pipeline returns all allocated blocks to the slab.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- A linked item reserves its linkage word for the kernel. Enqueueing it again before removal can corrupt list membership. Wait for ownership to return or allocate a distinct item.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The solution uses a separate LIFO and separate items, preserving FIFO order 10,11,12 and demonstrating LIFO order 12,11,10.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The practical app already has a sequence field. The solution adds a continuity check at the consumer and retains the final free-block count of four. Each allocated item is freed once.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: A linked item reserves its linkage word for the kernel. Enqueueing it again before removal can corrupt list membership. Wait for ownership to return or allocate a distinct item.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: After the consumer has finished and the ownership protocol returns the item. Merely completing k_fifo_put does not return ownership.
- Follow-up: A linked item reserves its linkage word for the kernel. Enqueueing it again before removal can corrupt list membership. Wait for ownership to return or allocate a distinct item.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. After the consumer has finished and the ownership protocol returns the item. Merely completing k_fifo_put does not return ownership.
- Use separate lists or copies when multiple consumers need the same payload. One item cannot belong to several intrusive queues at once. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst
