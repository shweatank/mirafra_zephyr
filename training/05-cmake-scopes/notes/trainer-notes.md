# CMake PRIVATE, PUBLIC and INTERFACE: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: CMake PRIVATE, PUBLIC and INTERFACE



- Open with the embedded problem: A library compiles, but its caller cannot find the public header.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward cmake usage requirements describe what a target needs itself and what it passes to targets that link to it.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. CMake usage requirements describe what a target needs itself and what it passes to targets that link to it.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 05-cmake-scopes. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A library compiles, but its caller cannot find the public header.
- Use the subsequent example as evidence for one behavior at a time. These keywords control target usage requirements. They do not implement C access control.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- CMake generates a build graph; Ninja executes it; Kconfig and devicetree generate different configuration artifacts. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- PRIVATE applies a requirement to the target itself. Its consumers do not inherit that requirement. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 6: PRIVATE: this target

One concept at a time

- CMake generates a build graph; Ninja executes it; Kconfig and devicetree generate different configuration artifacts.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Both the target compiling its own sources and consumers that link against it.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 7: PUBLIC: target and consumers

One concept at a time

- Preprocessing expands macros, compilation emits objects and linking resolves symbols and places sections.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A source listed PUBLIC may propagate as a source to consumers. Avoid exporting implementation .c files accidentally.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 8: INTERFACE: consumers

One concept at a time

- Conditional code follows the resolved configuration; keep configuration and the frozen manifest with test evidence.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- These keywords control target usage requirements. They do not implement C access control.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 9: Public headers and private sources

One concept at a time

- Conditional code follows the resolved configuration; keep configuration and the frozen manifest with test evidence.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A source listed PUBLIC may propagate as a source to consumers. Avoid exporting implementation .c files accidentally.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/CMakeLists.txt, line 7

- The slide shows an excerpt only. Open the full examples/minimal/CMakeLists.txt and inspect its inputs, declarations, target usage or execution behavior.
- PRIVATE applies a requirement to the target itself. Its consumers do not inherit that requirement.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal app prints alarm=1. The practical app prints milli_c=31000 alarm=1.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/CMakeLists.txt, line 13

- The slide shows an excerpt only. Open the full examples/practical/CMakeLists.txt and inspect its inputs, declarations, target usage or execution behavior.
- INTERFACE propagates a requirement to consumers without applying it to compilation of the declaring target.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal app prints alarm=1. The practical app prints milli_c=31000 alarm=1.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Preprocessing expands macros, compilation emits objects and linking resolves symbols and places sections.
- PUBLIC applies a requirement to the target and also propagates it to consumers.
- Pause at the first operation that can fail. Ask what remains valid if it fails. A source listed PUBLIC may propagate as a source to consumers. Avoid exporting implementation .c files accidentally.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Conditional code follows the resolved configuration; keep configuration and the frozen manifest with test evidence.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The minimal app prints alarm=1. The practical app prints milli_c=31000 alarm=1.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Change `target_include_directories(td_policy PRIVATE include)` to PUBLIC for the exported API directory. Avoid a global include_directories call, which can conceal an incorrect target dependency.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The exercise starter intentionally changes the td_policy public include path to PRIVATE. td_policy still finds its header, but app cannot include it. Restore PUBLIC in the solution. Keep the internal directory PRIVATE.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The practical reference declares `add_library(td_units INTERFACE)`, assigns its helper include path with INTERFACE, and links app to td_units. The helper converts 31 C to 31000 mC before policy evaluation.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change `target_include_directories(td_policy PRIVATE include)` to PUBLIC for the exported API directory. Avoid a global include_directories call, which can conceal an incorrect target dependency.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: Both the target compiling its own sources and consumers that link against it.
- Follow-up: Change `target_include_directories(td_policy PRIVATE include)` to PUBLIC for the exported API directory. Avoid a global include_directories call, which can conceal an incorrect target dependency.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. Both the target compiling its own sources and consumers that link against it.
- Use PUBLIC for an API include directory. Use PRIVATE for implementation sources and internal headers. An INTERFACE library can carry header-only requirements. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst
