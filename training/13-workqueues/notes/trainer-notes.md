# Workqueues and delayable work: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Workqueues and delayable work



- Open with the embedded problem: Several interrupts request the same maintenance job while the previous request is still pending.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward a workqueue is a thread that executes submitted work handlers. delayable work becomes eligible after a timeout.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. A workqueue is a thread that executes submitted work handlers. Delayable work becomes eligible after a timeout.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 13-workqueues. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. Several interrupts request the same maintenance job while the previous request is still pending.
- Use the subsequent example as evidence for one behavior at a time. A blocking system-workqueue handler delays other users of that queue.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- The system workqueue is a shared thread; slow handlers delay unrelated work using the same queue. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- A work handler runs in thread context. The system workqueue shares its execution time across users. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 6: A worker thread executes jobs

One concept at a time

- The system workqueue is a shared thread; slow handlers delay unrelated work using the same queue.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. Requests for the same work item can coalesce. Use a queue or separate counter when each occurrence must be retained.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 7: One work item can coalesce requests

One concept at a time

- Delayable work combines a timeout with queued execution; reschedule changes its deadline according to API semantics.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Expiry means eligible for submission. A busy queue adds execution delay.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 8: Schedule and reschedule

One concept at a time

- A dedicated workqueue isolates slow operations at the cost of another stack and scheduler object.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A blocking system-workqueue handler delays other users of that queue.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 9: Lifetime and synchronized shutdown

One concept at a time

- Repeated submits can coalesce; cancellation needs synchronization before freeing handler-owned context.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Expiry means eligible for submission. A busy queue adds execution delay.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 15

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- A work handler runs in thread context. The system workqueue shares its execution time across users.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. Delayed work runs once after the rescheduled delay. The counted-work example reports event batches.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 24

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- k_work_schedule keeps an existing delay. k_work_reschedule changes the pending deadline.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. Delayed work runs once after the rescheduled delay. The counted-work example reports event batches.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Delayable work combines a timeout with queued execution; reschedule changes its deadline according to API semantics.
- Submitting the same pending work item can coalesce requests. Keep a separate count when every occurrence matters.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Expiry means eligible for submission. A busy queue adds execution delay.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- A dedicated workqueue isolates slow operations at the cost of another stack and scheduler object.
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

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. Delayed work runs once after the rescheduled delay. The counted-work example reports event batches.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Use static storage or an owner object that outlives every pending/running use. Stop the source, then use an appropriate synchronized cancel or flush before freeing the owner.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The starter uses schedule for the second request. An existing one-second delay stays in effect. The corrected reference uses reschedule so the deadline moves to 250 ms after the second request.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The reference reduces the synthetic producer period to 20 ms. Compare the separately counted events with handler invocations. Equal counts on a quiet run do not prove that coalescing cannot occur under load.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Use static storage or an owner object that outlives every pending/running use. Stop the source, then use an appropriate synchronized cancel or flush before freeing the owner.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. Requests for the same work item can coalesce. Use a queue or separate counter when each occurrence must be retained.
- Follow-up: Use static storage or an owner object that outlives every pending/running use. Stop the source, then use an appropriate synchronized cancel or flush before freeing the owner.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. Requests for the same work item can coalesce. Use a queue or separate counter when each occurrence must be retained.
- Synchronize cancellation or flushing before releasing an object containing work. Work storage must remain valid while pending or running. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst
