# Flash partitions, NVS and settings: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Flash partitions, NVS and settings



- Open with the embedded problem: A device loses its configuration at reset or wears out flash by writing too frequently.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward a flash partition reserves a region. nvs stores id/value records, while settings maps named configuration values to a storage backend.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. A flash partition reserves a region. NVS stores ID/value records, while settings maps named configuration values to a storage backend.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 32-storage. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A device loses its configuration at reset or wears out flash by writing too frequently.
- Use the subsequent example as evidence for one behavior at a time. The native examples use a simulated flash partition. Persistence across processes depends on the simulator backing-file configuration.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Flash programming and erasing have granularity and alignment rules; erased value and write blocks are device properties. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Flash has erase and write constraints. Use the driver-reported geometry and keep partition ownership clear. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 6: Flash geometry and ownership

One concept at a time

- Flash programming and erasing have granularity and alignment rules; erased value and write blocks are device properties.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. The application must provide a suitable flash region and geometry. Confirm the resolved partition map.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 7: NVS records in a partition

One concept at a time

- Fixed partitions reserve address ranges; compare offsets/sizes before combining storage and firmware slots.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Do not copy an arbitrary flash layout over a bootloader or application region.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 8: Named settings and backend

One concept at a time

- Flash areas restrict operations to a selected partition; offsets inside the area are relative.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- The native examples use a simulated flash partition. Persistence across processes depends on the simulator backing-file configuration.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 9: Save changes and test recovery

One concept at a time

- NVS maps IDs to records on erase sectors, using metadata to recover from interrupted writes.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Do not copy an arbitrary flash layout over a bootloader or application region.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 21

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Flash has erase and write constraints. Use the driver-reported geometry and keep partition ownership clear.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. NVS increments its stored count on each run with the same backing file. Settings first saves 31000 and later loads it.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 25

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- settings separates named configuration from the chosen persistence backend. Register a handler before loading.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. NVS increments its stored count on each run with the same backing file. Settings first saves 31000 and later loads it.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Fixed partitions reserve address ranges; compare offsets/sizes before combining storage and firmware slots.
- NVS mounts a defined flash area and stores small records by ID. Check mount, read and write results.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Do not copy an arbitrary flash layout over a bootloader or application region.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Flash areas restrict operations to a selected partition; offsets inside the area are relative.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. NVS increments its stored count on each run with the same backing file. Settings first saves 31000 and later loads it.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Compare incoming value with current state and call settings_save_one only when a meaningful change occurs. Update the in-memory state after successful persistence, and choose a documented wear/latency policy.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Run the NVS executable twice with `-flash=/absolute/path/to/lab-flash.bin`. The second stored count should be one larger. Use an isolated file for this app, and keep it out of Git.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Add a second settings key only after validating its name, exact length and legal range in the handler. The supplied reference demonstrates these checks for td/threshold and change-only saving.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Compare incoming value with current state and call settings_save_one only when a meaningful change occurs. Update the in-memory state after successful persistence, and choose a documented wear/latency policy.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. The application must provide a suitable flash region and geometry. Confirm the resolved partition map.
- Follow-up: Compare incoming value with current state and call settings_save_one only when a meaningful change occurs. Update the in-memory state after successful persistence, and choose a documented wear/latency policy.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. The application must provide a suitable flash region and geometry. Confirm the resolved partition map.
- Avoid writing on every sample. Store meaningful changes and test interrupted-write recovery under the actual hardware. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst
