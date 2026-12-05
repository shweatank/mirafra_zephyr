# Atomics and ring buffers: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Atomics and ring buffers



- Open with the embedded problem: A byte stream arrives in fragments, and one read ends in the middle of a frame.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward a ring buffer stores a bounded byte stream. atomic operations safely update individual shared atomic values.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. A ring buffer stores a bounded byte stream. Atomic operations safely update individual shared atomic values.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 20-atomics-ringbuffers. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A byte stream arrives in fragments, and one read ends in the middle of a frame.
- Use the subsequent example as evidence for one behavior at a time. A ring buffer is a stream, so read boundaries do not necessarily match message boundaries.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- A ring buffer stores bytes with separate producer/consumer positions; multi-producer access requires external serialization. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- ring_buf_put and ring_buf_get can transfer fewer bytes than requested. Preserve the remaining portion. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 6: Handle partial transfers

One concept at a time

- A ring buffer stores bytes with separate producer/consumer positions; multi-producer access requires external serialization.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. The parser must support partial frames and multiple frames within one read.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 7: Parse across chunk boundaries

One concept at a time

- Pointer transfer needs a clear allocation, consumption and release owner; copying and lifetime are separate concerns.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- volatile alone does not publish a buffer safely to another CPU or device.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 8: Producer and consumer roles

One concept at a time

- Separate acquisition from processing so slow consumers do not run in the acquisition context.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A ring buffer is a stream, so read boundaries do not necessarily match message boundaries.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 9: Atomics and hardware coherence

One concept at a time

- CPU ordering and DMA cache visibility are different problems; a barrier alone does not clean dirty cache lines.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- volatile alone does not publish a buffer safely to another CPU or device.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 6

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- ring_buf_put and ring_buf_get can transfer fewer bytes than requested. Preserve the remaining portion.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal stream accepts a bounded prefix. The practical parser decodes fragmented frames safely.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 30

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- A single producer and single consumer have a special ownership pattern. Multiple producers or consumers need added synchronization.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal stream accepts a bounded prefix. The practical parser decodes fragmented frames safely.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Pointer transfer needs a clear allocation, consumption and release owner; copying and lifetime are separate concerns.
- A parser retains state across chunks and validates length before writing into its destination.
- Pause at the first operation that can fail. Ask what remains valid if it fails. volatile alone does not publish a buffer safely to another CPU or device.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Separate acquisition from processing so slow consumers do not run in the acquisition context.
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

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The minimal stream accepts a bounded prefix. The practical parser decodes fragmented frames safely.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Reject a length above sizeof(parser.payload) before writing payload bytes. Reset or resynchronize parser state on rejection. The preserved td_parser implementation contains the bounds and checksum checks.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The ring buffer accepts eight of ten bytes. Drain it, then retry the unaccepted two bytes from input+accepted. The solution demonstrates this bounded remainder transfer.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The practical reference keeps parser state and accepts one byte at a time. Test two-byte and mixed-size chunks while preserving the same frame contents and checksum.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Reject a length above sizeof(parser.payload) before writing payload bytes. Reset or resynchronize parser state on rejection. The preserved td_parser implementation contains the bounds and checksum checks.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. The parser must support partial frames and multiple frames within one read.
- Follow-up: Reject a length above sizeof(parser.payload) before writing payload bytes. Reset or resynchronize parser state on rejection. The preserved td_parser implementation contains the bounds and checksum checks.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. The parser must support partial frames and multiple frames within one read.
- Atomics provide ordered operations on atomic values. DMA cache maintenance and shared-memory device ordering need separate target-specific treatment. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst
