# Slabs, heaps and stack analysis: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Slabs, heaps and stack analysis



- Open with the embedded problem: An allocation fails after the device has run for a long time.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward memory management controls allocation, lifetime and access. a slab offers fixed-size blocks, while a heap serves variable sizes.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. Memory management controls allocation, lifetime and access. A slab offers fixed-size blocks, while a heap serves variable sizes.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 19-memory. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. An allocation fails after the device has run for a long time.
- Use the subsequent example as evidence for one behavior at a time. A free pointer must belong to the correct allocator.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Static storage persists for the program; stack storage belongs to a call/thread; heap storage requires explicit release. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Check every allocation result. Bounded pools make maximum outstanding objects visible. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 6: Capacity and allocation failure

One concept at a time

- Static storage persists for the program; stack storage belongs to a call/thread; heap storage requires explicit release.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. Available capacity, fragmentation, competing users and allocation sizes can change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 7: The final user releases storage

One concept at a time

- Check allocations, bound sizes and free exactly once; avoid unpredictable heap use in critical paths.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A passing native test does not establish an STM32 stack budget.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 8: Measure stack usage

One concept at a time

- Memory slabs allocate equal-size blocks and bound allocation behavior and memory use.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A free pointer must belong to the correct allocator.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 9: MPU and access protection

One concept at a time

- Pools make capacity explicit; general heap fragmentation can make a large allocation fail despite free bytes.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A passing native test does not establish an STM32 stack budget.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 4

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Check every allocation result. Bounded pools make maximum outstanding objects visible.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. Two slab allocations fit, the next fails, and a released block can be reused. Pool ownership stays balanced.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 22

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Stack measurements describe observed usage under tested paths. Leave headroom for untested paths and interrupt behavior.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. Two slab allocations fit, the next fails, and a released block can be reused. Pool ownership stays balanced.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Check allocations, bound sizes and free exactly once; avoid unpredictable heap use in critical paths.
- Release a block exactly once after its final user finishes. Do not free a queued buffer.
- Pause at the first operation that can fail. Ask what remains valid if it fails. A passing native test does not establish an STM32 stack budget.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Memory slabs allocate equal-size blocks and bound allocation behavior and memory use.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. Two slab allocations fit, the next fails, and a released block can be reused. Pool ownership stays balanced.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Keep the buffer until its final asynchronous user completes. Transfer exclusive ownership through the queue, or use a reference-counted scheme with one release per owner.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: After freeing the first slab block, allocate again and check that it succeeds. Clear the old pointer to prevent a duplicate free. The solution supplies this exact sequence.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The practical app allocates at most the four slab blocks and returns each after consumption. Wait for the consumer to join and verify k_mem_slab_num_free_get returns four.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Keep the buffer until its final asynchronous user completes. Transfer exclusive ownership through the queue, or use a reference-counted scheme with one release per owner.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. Available capacity, fragmentation, competing users and allocation sizes can change.
- Follow-up: Keep the buffer until its final asynchronous user completes. Transfer exclusive ownership through the queue, or use a reference-counted scheme with one release per owner.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. Available capacity, fragmentation, competing users and allocation sizes can change.
- MPU and userspace features restrict access on supported targets. Allocation alone does not provide memory protection. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst
