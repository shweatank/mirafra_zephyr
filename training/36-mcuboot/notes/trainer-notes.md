# Sysbuild, MCUboot and signed updates: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Sysbuild, MCUboot and signed updates



- Open with the embedded problem: A failed trial update must return to a working image instead of permanently disabling the product.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward mcuboot verifies and selects firmware images. sysbuild coordinates multiple images such as the bootloader and application.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. MCUboot verifies and selects firmware images. Sysbuild coordinates multiple images such as the bootloader and application.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 36-mcuboot. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A failed trial update must return to a working image instead of permanently disabling the product.
- Use the subsequent example as evidence for one behavior at a time. Factory flashing a bootloader and app does not prove OTA transfer or rollback.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- MCUboot chooses and verifies an application; it is a separate firmware image, not a library replacing main. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Signing authenticates an image according to the bootloader policy. Transport moves bytes to an update slot. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 6: Authentication and transport

One concept at a time

- MCUboot chooses and verifies an application; it is a separate firmware image, not a library replacing main.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. A valid signature checks authenticity and integrity under the configured policy. Application health still needs testing.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 7: Image slots and update mode

One concept at a time

- Sysbuild orchestrates image dependencies and per-image configuration with distinct output directories.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Use disposable local workshop keys. Keep private signing keys outside Git.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 8: Health before confirmation

One concept at a time

- Headers/trailers and slot alignment depend on the chosen boot strategy; do not invent slot sizes.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Factory flashing a bootloader and app does not prove OTA transfer or rollback.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 9: Test recovery deliberately

One concept at a time

- Signing authenticates an image; encryption hides contents; the mechanisms solve different requirements.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Use disposable local workshop keys. Keep private signing keys outside Git.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 5

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Signing authenticates an image according to the bootloader policy. Transport moves bytes to an update slot.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The application prints its health decision and confirmation return code. This alone does not demonstrate an update or rollback.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 5

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- A test upgrade boots a trial image. Confirm only after the required health checks complete.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The application prints its health decision and confirmation return code. This alone does not demonstrate an update or rollback.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Sysbuild orchestrates image dependencies and per-image configuration with distinct output directories.
- Image slots, trailers and update mode must match the board flash layout and selected MCUboot configuration.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Use disposable local workshop keys. Keep private signing keys outside Git.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Headers/trailers and slot alignment depend on the chosen boot strategy; do not invent slot sizes.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 14: Build and run the example

Target: stm32f4_disco. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- This route requires hardware or the additional QEMU/MCUboot dependencies. No physical-board execution is claimed.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The application prints its health decision and confirmation return code. This alone does not demonstrate an update or rollback.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Evaluate mandatory health criteria before calling boot_write_img_confirmed. To observe rollback, first stage a real test upgrade using a compatible update mode and layout. Skipping confirmation in a factory image alone is insufficient.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: After sysbuild, inspect domains.yaml and the image-specific configurations. Identify which image verifies signatures and which image contains application main.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Use the STM32F407 workflow in WORKFLOW.md with the MCUboot module and Arm toolchain installed. Record the boot log, resolved slot layout, signed artifact and confirmation result. A compiled signed image is not a physical boot test.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Evaluate mandatory health criteria before calling boot_write_img_confirmed. To observe rollback, first stage a real test upgrade using a compatible update mode and layout. Skipping confirmation in a factory image alone is insufficient.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. A valid signature checks authenticity and integrity under the configured policy. Application health still needs testing.
- Follow-up: Evaluate mandatory health criteria before calling boot_write_img_confirmed. To observe rollback, first stage a real test upgrade using a compatible update mode and layout. Skipping confirmation in a factory image alone is insufficient.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. A valid signature checks authenticity and integrity under the configured policy. Application health still needs testing.
- Rollback behavior depends on the selected update mode and layout. Exercise success, failed health check and interrupted transfer separately. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst
