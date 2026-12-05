# Build flow and generated files: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Build flow and generated files



- Open with the embedded problem: A device lookup fails at link time, but the C source looks correct.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward the build transforms hardware descriptions, feature requests, and c files into a linked firmware image.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. The build transforms hardware descriptions, feature requests, and C files into a linked firmware image.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 03-build-generated. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A device lookup fails at link time, but the C source looks correct.
- Use the subsequent example as evidence for one behavior at a time. Edit source inputs, then rebuild. Generated files are evidence, not the normal editing location.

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
- Configuration resolves Devicetree and Kconfig before compiling the application. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 6: Configuration comes first

One concept at a time

- CMake generates a build graph; Ninja executes it; Kconfig and devicetree generate different configuration artifacts.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- build/zephyr/.config. prj.conf is a request, while .config is the resolved result.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 7: Compile and link

One concept at a time

- Preprocessing expands macros, compilation emits objects and linking resolves symbols and places sections.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A stale build folder can hide a configuration change. Use a pristine build when required.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 8: Read generated evidence

One concept at a time

- Inspect generated symbols and sections using the actual cross-toolchain selected for this build.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Edit source inputs, then rebuild. Generated files are evidence, not the normal editing location.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 9: ELF, map, HEX and BIN

One concept at a time

- Use the exact compiler command from compile_commands.json, replace -c with -E, and remove its object-output/dependency flags.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A stale build folder can hide a configuration change. Use a pristine build when required.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 3

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Configuration resolves Devicetree and Kconfig before compiling the application.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The final hardware and software files agree with their source inputs. The ELF contains the application symbols.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 5

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- zephyr.dts shows resolved hardware. .config shows resolved software features.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The final hardware and software files agree with their source inputs. The ELF contains the application symbols.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Preprocessing expands macros, compilation emits objects and linking resolves symbols and places sections.
- The compiler processes each translation unit. The linker connects objects and libraries.
- Pause at the first operation that can fail. Ask what remains valid if it fails. A stale build folder can hide a configuration change. Use a pristine build when required.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Inspect generated symbols and sections using the actual cross-toolchain selected for this build.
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

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The final hardware and software files agree with their source inputs. The ELF contains the application symbols.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Check node status in zephyr.dts, compatible-to-driver matching, driver CONFIG values in .config, and driver source selection in CMake. DEVICE_DT_GET cannot create an object whose driver was never linked.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Locate `build/zephyr/.config`, `build/zephyr/zephyr.dts`, `build/zephyr/include/generated/zephyr/autoconf.h`, and `build/zephyr/zephyr.elf`. Match a configured option and node across input and generated output.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Pass `-- -DCMAKE_EXPORT_COMPILE_COMMANDS=ON` to west build. Open build/compile_commands.json, locate src/main.c and reuse that command with preprocessing flags in a private output directory. Preserve its include paths and definitions.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Check node status in zephyr.dts, compatible-to-driver matching, driver CONFIG values in .config, and driver source selection in CMake. DEVICE_DT_GET cannot create an object whose driver was never linked.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: build/zephyr/.config. prj.conf is a request, while .config is the resolved result.
- Follow-up: Check node status in zephyr.dts, compatible-to-driver matching, driver CONFIG values in .config, and driver source selection in CMake. DEVICE_DT_GET cannot create an object whose driver was never linked.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. build/zephyr/.config. prj.conf is a request, while .config is the resolved result.
- The ELF keeps symbols for debugging. A map file explains memory placement. HEX and BIN serve different flashing workflows. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst
