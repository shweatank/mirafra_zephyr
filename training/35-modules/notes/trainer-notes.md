# Modules and west manifests: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Modules and west manifests



- Open with the embedded problem: Several applications copy the same policy source and slowly diverge.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward a zephyr module packages reusable build integration, configuration and source. a west manifest pins repositories in a workspace.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. A Zephyr module packages reusable build integration, configuration and source. A west manifest pins repositories in a workspace.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 35-modules. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. Several applications copy the same policy source and slowly diverge.
- Use the subsequent example as evidence for one behavior at a time. A folder named module does not automatically register a Zephyr module.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- A module descriptor connects external code to CMake/Kconfig and can provide DTS/board roots. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- zephyr/module.yml identifies the module build and Kconfig entry points. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 6: The module metadata file

One concept at a time

- A module descriptor connects external code to CMake/Kconfig and can provide DTS/board roots.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Before find_package(Zephyr), so module discovery can include the requested module during configuration.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 7: Discover the module

One concept at a time

- The manifest pins a module revision; local overrides should be explicit and reproducible.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Check build configuration output to confirm the intended module was found.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 8: Expose a reusable API

One concept at a time

- Use stable internal interfaces and tests so shared modules do not depend on one application's globals.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A folder named module does not automatically register a Zephyr module.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 9: Freeze dependency revisions

One concept at a time

- Use stable internal interfaces and tests so shared modules do not depend on one application's globals.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Check build configuration output to confirm the intended module was found.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/module/zephyr/module.yml, line 1

- The slide shows an excerpt only. Open the full examples/minimal/module/zephyr/module.yml and inspect its inputs, declarations, target usage or execution behavior.
- zephyr/module.yml identifies the module build and Kconfig entry points.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The consumer prints module alarm=1 from the local reusable policy module.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/CMakeLists.txt, line 3

- The slide shows an excerpt only. Open the full examples/practical/CMakeLists.txt and inspect its inputs, declarations, target usage or execution behavior.
- The module CMake file adds the reusable library, while its public headers expose the intended API.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The consumer prints module alarm=1 from the local reusable policy module.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- The manifest pins a module revision; local overrides should be explicit and reproducible.
- ZEPHYR_EXTRA_MODULES can add a local module before find_package(Zephyr). A west-managed module can be discovered through the workspace.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Check build configuration output to confirm the intended module was found.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Use stable internal interfaces and tests so shared modules do not depend on one application's globals.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The consumer prints module alarm=1 from the local reusable policy module.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Read module-discovery output, module.yml paths, the module CMakeLists source list and the consumer link dependency. A header declaration alone does not supply the linked implementation.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change the reusable module threshold comparison input or function policy, rebuild, and observe the consumer result. The consumer includes only td_policy.h.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The practical solution adds CONFIG_TD_POLICY_THRESHOLD to the module Kconfig and uses the resolved value in the consumer. The module is registered before find_package(Zephyr).
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Read module-discovery output, module.yml paths, the module CMakeLists source list and the consumer link dependency. A header declaration alone does not supply the linked implementation.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: Before find_package(Zephyr), so module discovery can include the requested module during configuration.
- Follow-up: Read module-discovery output, module.yml paths, the module CMakeLists source list and the consumer link dependency. A header declaration alone does not supply the linked implementation.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. Before find_package(Zephyr), so module discovery can include the requested module during configuration.
- Freeze the manifest for reproducible revisions. Keep temporary build paths and machine-specific settings outside the manifest. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst
