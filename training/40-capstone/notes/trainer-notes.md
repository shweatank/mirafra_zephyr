# Integrated monitoring capstone: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Integrated monitoring capstone



- Open with the embedded problem: A monitoring product must collect data, apply a policy, retain configuration and expose failures without blocking acquisition.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward the capstone combines independently owned acquisition, processing, persistence and diagnostics through bounded interfaces.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. The capstone combines independently owned acquisition, processing, persistence and diagnostics through bounded interfaces.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 40-capstone. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A monitoring product must collect data, apply a policy, retain configuration and expose failures without blocking acquisition.
- Use the subsequent example as evidence for one behavior at a time. The included simulator capstone does not claim a physical sensor, radio or signed update integration.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Separate acquisition, policy and transport; queues preserve records while zbus publishes shared state to multiple consumers. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Acquisition publishes timestamped readings with explicit validity. Processing owns the alarm policy. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 6: Own acquisition and policy

One concept at a time

- Separate acquisition, policy and transport; queues preserve records while zbus publishes shared state to multiple consumers.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- They let downstream code distinguish a fresh valid measurement from stale data or a failed acquisition.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 7: Queue records and publish state

One concept at a time

- Expose selected sensor values over GATT and persist configuration through a tested settings backend.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- The board extension requires verified sensor wiring, persistence layout, radio setup and update recovery evidence.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 8: Persist configuration changes

One concept at a time

- A two-board protocol needs command IDs, completion ACKs, retries and duplicate suppression across reconnection.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- The included simulator capstone does not claim a physical sensor, radio or signed update integration.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 9: Inject faults and verify evidence

One concept at a time

- Stage a signed update through a real transport, test boot, confirm after health checks and prove rollback separately.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- The board extension requires verified sensor wiring, persistence layout, radio setup and update recovery evidence.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 20

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Acquisition publishes timestamped readings with explicit validity. Processing owns the alarm policy.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The native pipeline publishes valid and invalid synthetic records, saves/loads threshold 31000, and reports invalid=1 dropped=0 under normal load.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 59

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Settings stores a threshold in simulated flash. Save configuration changes rather than every reading.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The native pipeline publishes valid and invalid synthetic records, saves/loads threshold 31000, and reports invalid=1 dropped=0 under normal load.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Expose selected sensor values over GATT and persist configuration through a tested settings backend.
- A message queue preserves accepted records. zbus publishes the latest processed state to observers.
- Pause at the first operation that can fail. Ask what remains valid if it fails. The board extension requires verified sensor wiring, persistence layout, radio setup and update recovery evidence.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- A two-board protocol needs command IDs, completion ACKs, retries and duplicate suppression across reconnection.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The native pipeline publishes valid and invalid synthetic records, saves/loads threshold 31000, and reports invalid=1 dropped=0 under normal load.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Make the consumer lower priority than the nonblocking producer, remove producer sleeps and reduce queue capacity to two. Keep invalid sample at sequence zero so an accepted invalid sample is visible. Count every rejected put, wait for the consumer to drain, and compare accepted+rejected with eight attempts.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change the synthetic alarm threshold from 30000 to 31000 in the minimal policy. Compare valid samples against the new inclusive threshold. The invalid sample must never report an active alarm.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Run the practical app twice with its own `-flash=/absolute/path/to/capstone.bin`. The first run saves 31000 and the second reports loaded_threshold=31000 without an unnecessary rewrite.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Make the consumer lower priority than the nonblocking producer, remove producer sleeps and reduce queue capacity to two. Keep invalid sample at sequence zero so an accepted invalid sample is visible. Count every rejected put, wait for the consumer to drain, and compare accepted+rejected with eight attempts.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: They let downstream code distinguish a fresh valid measurement from stale data or a failed acquisition.
- Follow-up: Make the consumer lower priority than the nonblocking producer, remove producer sleeps and reduce queue capacity to two. Keep invalid sample at sequence zero so an accepted invalid sample is visible. Count every rejected put, wait for the consumer to drain, and compare accepted+rejected with eight attempts.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. They let downstream code distinguish a fresh valid measurement from stale data or a failed acquisition.
- Test overload, invalid readings, restart and failed configuration updates. Keep board adapters separate from the synthetic test source. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst
