# Time, deadlines and kernel timers: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Time, deadlines and kernel timers



- Open with the embedded problem: A loop that sleeps after processing drifts away from its intended sampling schedule.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward a timeout expresses a wait. a deadline describes when work should become due. timer expiry signals time passing.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. A timeout expresses a wait. A deadline describes when work should become due. Timer expiry signals time passing.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 11-timing. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A loop that sleeps after processing drifts away from its intended sampling schedule.
- Use the subsequent example as evidence for one behavior at a time. A counter wrap or clock-frequency change can invalidate a naive timing calculation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Uptime is monotonic since boot; cycles provide finer counters whose conversion depends on the configured frequency. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Uptime measures elapsed time since boot. A cycle counter has target-specific frequency and wrap behavior. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 6: Uptime and cycle counters

One concept at a time

- Uptime is monotonic since boot; cycles provide finer counters whose conversion depends on the configured frequency.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. It runs in interrupt context. Give a semaphore or submit work and let a thread perform blocking operations.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 7: Relative and absolute deadlines

One concept at a time

- Relative waits measure from the call; an absolute schedule targets a fixed time base.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A binary semaphore can combine several timer notifications into one available token.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 8: Timer callback context

One concept at a time

- A timer expiry handler runs in clock interrupt context; it may signal work but must not sleep.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A counter wrap or clock-frequency change can invalidate a naive timing calculation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 9: Due time and completion time

One concept at a time

- Measure before/after with a hardware-appropriate counter and account for logging overhead and counter wrap.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A binary semaphore can combine several timer notifications into one available token.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 9

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Uptime measures elapsed time since boot. A cycle counter has target-specific frequency and wrap behavior.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The one-shot reports one expiry. The absolute-deadline example reports five releases and their observed lateness.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 3

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- A kernel timer expiry function runs in system clock interrupt context. Signal a worker instead of doing blocking work there.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The one-shot reports one expiry. The absolute-deadline example reports five releases and their observed lateness.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Relative waits measure from the call; an absolute schedule targets a fixed time base.
- Repeated relative sleeps include processing time. Absolute deadlines help control drift.
- Pause at the first operation that can fail. Ask what remains valid if it fails. A binary semaphore can combine several timer notifications into one available token.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- A timer expiry handler runs in clock interrupt context; it may signal work but must not sleep.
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

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The one-shot reports one expiry. The absolute-deadline example reports five releases and their observed lateness.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- The semaphore limit of one coalesces repeated gives. Use a suitably bounded counting semaphore when only the count matters, or message records when each event carries data. Count saturation or rejected records explicitly.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change the one-shot delay from 500 ms to 250 ms. k_timer_status_sync still returns one expiry, and the next status read returns zero because reading consumes the recorded count.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change the bounded simulated work from 1000 us to 20000 us. The absolute-deadline example continues incrementing the target time by 100 ms. A relative sleep after work adds the work time to each period. Compare actual timestamps.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The semaphore limit of one coalesces repeated gives. Use a suitably bounded counting semaphore when only the count matters, or message records when each event carries data. Count saturation or rejected records explicitly.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. It runs in interrupt context. Give a semaphore or submit work and let a thread perform blocking operations.
- Follow-up: The semaphore limit of one coalesces repeated gives. Use a suitably bounded counting semaphore when only the count matters, or message records when each event carries data. Count saturation or rejected records explicitly.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. It runs in interrupt context. Give a semaphore or submit work and let a thread perform blocking operations.
- Measure due time, actual start, and completion separately. A timer period does not guarantee completion by that time. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst
