# zbus channels and observers: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: zbus channels and observers



- Open with the embedded problem: A sensor publisher should inform several modules without calling their private functions.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward zbus shares typed channel messages with registered observers. observer type affects context and message retention.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. zbus shares typed channel messages with registered observers. Observer type affects context and message retention.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 31-zbus. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A sensor publisher should inform several modules without calling their private functions.
- Use the subsequent example as evidence for one behavior at a time. A subscriber notification does not necessarily preserve a historical snapshot.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- zbus gives publishers a stable channel contract and observers a way to react without direct module references. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Define the message type and channel, then connect observers to that channel. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 6: Channels and observer registration

One concept at a time

- zbus gives publishers a stable channel contract and observers a way to react without direct module references.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- The publisher context. The callback executes synchronously as part of publication.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 7: Synchronous listener context

One concept at a time

- Normal subscribers queue channel references; message subscribers preserve per-publication message copies with capacity limits.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Listener work increases the publish call duration.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 8: Subscriber channel references

One concept at a time

- Listeners run in publisher context while the channel is locked; do not block or recursively acquire it.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A subscriber notification does not necessarily preserve a historical snapshot.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 9: Subscribers that retain copies

One concept at a time

- Validate a message before distributing it; handle failed publication and observer resource exhaustion.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Listener work increases the publish call duration.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 11

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Define the message type and channel, then connect observers to that channel.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The listener observes each synchronous publication. The practical pipeline reports sequence, validity and alarm state.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 20

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- A normal subscriber receives channel references. Reading later can return a newer channel message.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The listener observes each synchronous publication. The practical pipeline reports sequence, validity and alarm state.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Normal subscribers queue channel references; message subscribers preserve per-publication message copies with capacity limits.
- A listener callback executes synchronously in the publisher context. Keep it short and obey that context's restrictions.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Listener work increases the publish call duration.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Listeners run in publisher context while the channel is locked; do not block or recursively acquire it.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The listener observes each synchronous publication. The practical pipeline reports sequence, validity and alarm state.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- A normal subscriber queue carries a channel reference, so later reads can see the newest value. Select a message subscriber with sufficient bounded storage or copy records into an explicit queue when history matters.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change the initial synthetic publication from 25000 to 26000 mC. Every synchronous listener sees the new value for that publish.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The practical solution adds a second synchronous listener with a bounded publication counter. Both observers stay short and never block on unrelated work.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: A normal subscriber queue carries a channel reference, so later reads can see the newest value. Select a message subscriber with sufficient bounded storage or copy records into an explicit queue when history matters.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: The publisher context. The callback executes synchronously as part of publication.
- Follow-up: A normal subscriber queue carries a channel reference, so later reads can see the newest value. Select a message subscriber with sufficient bounded storage or copy records into an explicit queue when history matters.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. The publisher context. The callback executes synchronously as part of publication.
- A message subscriber receives message copies through its configured storage. Choose this deliberately when individual publications must be retained. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst
