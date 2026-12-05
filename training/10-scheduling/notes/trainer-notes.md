# Cooperative and preemptive scheduling: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Cooperative and preemptive scheduling



- Open with the embedded problem: An urgent ready thread waits because a cooperative thread keeps computing.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward the scheduler chooses an eligible ready thread according to priority and scheduling rules.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. The scheduler chooses an eligible ready thread according to priority and scheduling rules.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 10-scheduling. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. An urgent ready thread waits because a cooperative thread keeps computing.
- Use the subsequent example as evidence for one behavior at a time. Use bounded CPU work. Busy waiting and sleeping have very different scheduling effects.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Cooperative threads run until they block/yield or an applicable higher execution context takes over; preemptive threads can be preempted. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Lower numerical priority means higher scheduling priority. Negative priorities are cooperative. Nonnegative priorities are preemptive. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 6: The priority number scale

One concept at a time

- Cooperative threads run until they block/yield or an applicable higher execution context takes over; preemptive threads can be preempted.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. Yield considers eligible ready threads at the same or higher priority. Use a blocking design when lower-priority work needs CPU time.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 7: Cooperative execution

One concept at a time

- In Zephyr a numerically smaller scheduling priority is higher; valid cooperative and preemptive ranges are configured.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Do not use a printed order as a proof of worst-case response time.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 8: Yield and sleep

One concept at a time

- Yield offers execution to eligible peers; sleep blocks for time; abort terminates a thread and requires resource cleanup planning.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Use bounded CPU work. Busy waiting and sleeping have very different scheduling effects.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 9: Time slicing and starvation

One concept at a time

- High-priority CPU-bound code can starve lower priorities; bound work and block on events instead of spinning.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Do not use a printed order as a proof of worst-case response time.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 12

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Lower numerical priority means higher scheduling priority. Negative priorities are cooperative. Nonnegative priorities are preemptive.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The logs show the bounded worker burst and main ticks. Compare order and delays between cooperative and preemptive variants.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 12

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- k_yield does not promise CPU time to lower-priority threads. Blocking or sleeping makes other eligible work possible.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The logs show the bounded worker burst and main ticks. Compare order and delays between cooperative and preemptive variants.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- In Zephyr a numerically smaller scheduling priority is higher; valid cooperative and preemptive ranges are configured.
- A cooperative thread keeps the CPU until it becomes unready or yields to an eligible peer or higher-priority thread. Interrupts can still occur.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Do not use a printed order as a proof of worst-case response time.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Yield offers execution to eligible peers; sleep blocks for time; abort terminates a thread and requires resource cleanup planning.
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

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The logs show the bounded worker burst and main ticks. Compare order and delays between cooperative and preemptive variants.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- k_yield does not make a lower-priority thread eligible ahead of a ready higher-priority thread. Wait on an event, block for data or deliberately sleep when the task has no work.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change worker priority from 5 to 2. Compare its eligibility with main and predict the effect at the delayed start. Main still sleeps between ticks.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Build both provided variants. The practical worker uses K_PRIO_COOP(0) and performs a bounded 20 ms CPU burst. The native timing model may not reproduce MCU preemption timing, so confirm the scheduling conclusion on a physical target or architecture-appropriate emulator.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: k_yield does not make a lower-priority thread eligible ahead of a ready higher-priority thread. Wait on an event, block for data or deliberately sleep when the task has no work.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. Yield considers eligible ready threads at the same or higher priority. Use a blocking design when lower-priority work needs CPU time.
- Follow-up: k_yield does not make a lower-priority thread eligible ahead of a ready higher-priority thread. Wait on an event, block for data or deliberately sleep when the task has no work.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. Yield considers eligible ready threads at the same or higher priority. Use a blocking design when lower-priority work needs CPU time.
- Time slicing concerns eligible threads at the configured priorities. It cannot fix a permanently ready higher-priority loop. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst
