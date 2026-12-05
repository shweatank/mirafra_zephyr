# Setup, west, build and flash: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Setup, west, build and flash



- Open with the embedded problem: Two engineers build the same application with different source revisions and get different results.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward west manages a workspace of git repositories and provides zephyr build and flashing commands.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. west manages a workspace of Git repositories and provides Zephyr build and flashing commands.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 02-setup-west. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. Two engineers build the same application with different source revisions and get different results.
- Use the subsequent example as evidence for one behavior at a time. A successful compile does not prove the probe or wiring works.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- A virtual environment isolates Python tools; the SDK provides target toolchains and host utilities. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- A Python virtual environment keeps the workshop tools separate from other Python projects. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 6: An isolated Python environment

One concept at a time

- A virtual environment isolates Python tools; the SDK provides target toolchains and host utilities.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- It checks out the module revisions described by the active manifest. It does not choose the latest revision of every module.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 7: Pin the workspace revision

One concept at a time

- The west manifest pins repositories; modules contribute drivers, libraries and build integration.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Record west list and the toolchain version before comparing results.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 8: Build for an exact target

One concept at a time

- Initialize once, update declared repositories, then build and use the board-specific flash/debug runner.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A successful compile does not prove the probe or wiring works.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 9: Flash and observe

One concept at a time

- An out-of-tree application can live beside zephyr without modifying the upstream source tree.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Record west list and the toolchain version before comparing results.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 3

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- A Python virtual environment keeps the workshop tools separate from other Python projects.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. Both build folders contain their own .config and zephyr.dts. Revisions match the captured environment.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 12

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Build for one exact board target. Use a different build directory when changing target or configuration.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. Both build folders contain their own .config and zephyr.dts. Revisions match the captured environment.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- The west manifest pins repositories; modules contribute drivers, libraries and build integration.
- Pin Zephyr to v4.2.0. west update fetches the module revisions selected by its manifest.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Record west list and the toolchain version before comparing results.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Initialize once, update declared repositories, then build and use the board-specific flash/debug runner.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. Both build folders contain their own .config and zephyr.dts. Revisions match the captured environment.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Run `west topdir` from the application directory. Compare that location with the intended workspace. Set ZEPHYR_BASE explicitly or use the correct initialized workspace and its active virtual environment.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Run `python --version`, `west --version`, `west topdir`, `west list`, `git -C "$ZEPHYR_BASE" rev-parse HEAD` and the selected compiler --version. Save actual command output, not the versions printed in this guide.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Build with two distinct `-d` directories, then run `diff -u build/first/zephyr/.config build/second/zephyr/.config`. If the inputs and targets match, configuration should agree. Absolute metadata paths can differ in other artifacts.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Run `west topdir` from the application directory. Compare that location with the intended workspace. Set ZEPHYR_BASE explicitly or use the correct initialized workspace and its active virtual environment.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: It checks out the module revisions described by the active manifest. It does not choose the latest revision of every module.
- Follow-up: Run `west topdir` from the application directory. Compare that location with the intended workspace. Set ZEPHYR_BASE explicitly or use the correct initialized workspace and its active virtual environment.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. It checks out the module revisions described by the active manifest. It does not choose the latest revision of every module.
- Flashing needs a supported runner and probe. A serial terminal reads the configured console, not the debug port automatically. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst
