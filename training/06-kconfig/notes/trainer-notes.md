# Kconfig and prj.conf: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Kconfig and prj.conf



- Open with the embedded problem: A requested feature stays disabled because its dependency is unavailable.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward kconfig defines available software choices and their rules. configuration fragments request values for those choices.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. Kconfig defines available software choices and their rules. Configuration fragments request values for those choices.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 06-kconfig. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A requested feature stays disabled because its dependency is unavailable.
- Use the subsequent example as evidence for one behavior at a time. CONFIG_ names in C come from generated configuration. Do not invent undefined symbols in prj.conf.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Dependencies restrict visibility and valid values; select forces a symbol and can bypass its dependencies, whereas imply is weaker. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Define an application symbol in Kconfig with its type, help text, default and valid range. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 6: Define an option

One concept at a time

- Dependencies restrict visibility and valid values; select forces a symbol and can bypass its dependencies, whereas imply is weaker.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- In an application or module Kconfig file. prj.conf requests the value of an option that already exists.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 7: Request and resolve a value

One concept at a time

- menuconfig explores the resolved configuration; persist intended changes in source configuration, not only generated .config.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A visible menu option does not guarantee every board can support its feature.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 8: Dependencies and selection

One concept at a time

- Application Kconfig must source the Zephyr tree and declare application options before they are used.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- CONFIG_ names in C come from generated configuration. Do not invent undefined symbols in prj.conf.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 9: Configuration fragments

One concept at a time

- Extra configuration fragments add software choices; devicetree overlays are a separate input.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A visible menu option does not guarantee every board can support its feature.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/Kconfig, line 3

- The slide shows an excerpt only. Open the full examples/minimal/Kconfig and inspect its inputs, declarations, target usage or execution behavior.
- Define an application symbol in Kconfig with its type, help text, default and valid range.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The output includes the configured period. Applying debug.conf changes the resolved period to 50 ms.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 6

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- depends on limits availability. select can force another symbol without satisfying all of its dependencies.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The output includes the configured period. Applying debug.conf changes the resolved period to 50 ms.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- menuconfig explores the resolved configuration; persist intended changes in source configuration, not only generated .config.
- Request a value in prj.conf. Read the final value from .config after configuration.
- Pause at the first operation that can fail. Ask what remains valid if it fails. A visible menu option does not guarantee every board can support its feature.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Application Kconfig must source the Zephyr tree and declare application options before they are used.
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

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The output includes the configured period. Applying debug.conf changes the resolved period to 50 ms.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- A request such as CONFIG_TD_PERIOD_MS=1 violates range 10–5000. Read the warning, choose a supported value, and rebuild. Do not edit generated autoconf.h.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Set CONFIG_TD_PERIOD_MS=200 in prj.conf. Confirm .config contains that value and the output identifies a 200 ms period.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Use `west build ... -- -DEXTRA_CONF_FILE=debug.conf`. The fragment selects CONFIG_TD_PERIOD_MS=50. Check the final .config instead of assuming the fragment won.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: A request such as CONFIG_TD_PERIOD_MS=1 violates range 10–5000. Read the warning, choose a supported value, and rebuild. Do not edit generated autoconf.h.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: In an application or module Kconfig file. prj.conf requests the value of an option that already exists.
- Follow-up: A request such as CONFIG_TD_PERIOD_MS=1 violates range 10–5000. Read the warning, choose a supported value, and rebuild. Do not edit generated autoconf.h.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. In an application or module Kconfig file. prj.conf requests the value of an option that already exists.
- A configuration fragment can specialize a build. Keep the selected fragments and resolved values in your evidence. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst
