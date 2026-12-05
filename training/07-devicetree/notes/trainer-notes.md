# Devicetree, bindings and overlays: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Devicetree, bindings and overlays



- Open with the embedded problem: The application must use a different hardware instance without changing its C logic.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward devicetree describes hardware instances and connections. a binding defines the properties expected for a compatible device.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. Devicetree describes hardware instances and connections. A binding defines the properties expected for a compatible device.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 07-devicetree. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. The application must use a different hardware instance without changing its C logic.
- Use the subsequent example as evidence for one behavior at a time. status = "okay" alone does not compile an unavailable driver.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Node labels identify source nodes, aliases expose board-independent application names, and phandles reference other nodes. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- A node label names a node in source. An alias gives application code a stable selection name. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 6: Node labels and aliases

One concept at a time

- Node labels identify source nodes, aliases expose board-independent application names, and phandles reference other nodes.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. The node identifier is a preprocessor token. DEVICE_DT_GET uses node information to refer to a generated device object.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 7: The chosen role

One concept at a time

- compatible matches a binding; status enables a node; reg and interrupts are interpreted by its bus and interrupt parent.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Check build/zephyr/zephyr.dts to confirm the overlay affected the intended node.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 8: Overlays and bindings

One concept at a time

- Bindings validate property names and types; a node alone does not create its software driver.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- status = "okay" alone does not compile an unavailable driver.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 9: Nodes and device objects

One concept at a time

- Pinctrl selects the SoC pin functions; copying another board's pinctrl can disconnect or electrically conflict with hardware.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Check build/zephyr/zephyr.dts to confirm the overlay affected the intended node.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/app.overlay, line 1

- The slide shows an excerpt only. Open the full examples/minimal/app.overlay and inspect its inputs, declarations, target usage or execution behavior.
- A node label names a node in source. An alias gives application code a stable selection name.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal app prints DT value=7. The virtual-driver application reads initial value 7 from its device.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/td_counter.c, line 22

- The slide shows an excerpt only. Open the full examples/practical/src/td_counter.c and inspect its inputs, declarations, target usage or execution behavior.
- An overlay modifies the board description at build time. A YAML binding validates device-specific properties.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal app prints DT value=7. The virtual-driver application reads initial value 7 from its device.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- compatible matches a binding; status enables a node; reg and interrupts are interpreted by its bus and interrupt parent.
- chosen properties identify a system role such as the console. They do not create a driver by themselves.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Check build/zephyr/zephyr.dts to confirm the overlay affected the intended node.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Bindings validate property names and types; a node alone does not create its software driver.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The minimal app prints DT value=7. The virtual-driver application reads initial value 7 from its device.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Remove initial-value from the training node to reproduce a binding error. Restore it because the binding marks the property required. Configuration should fail before C compilation when the required property is missing.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change initial-value from 7 to 9 in app.overlay. The build-time DT example prints DT value=9 after rebuilding.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The reference adds td1 with initial-value 100, instantiates it through the same driver macro, and reads both devices independently.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Remove initial-value from the training node to reproduce a binding error. Restore it because the binding marks the property required. Configuration should fail before C compilation when the required property is missing.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. The node identifier is a preprocessor token. DEVICE_DT_GET uses node information to refer to a generated device object.
- Follow-up: Remove initial-value from the training node to reproduce a binding error. Restore it because the binding marks the property required. Configuration should fail before C compilation when the required property is missing.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. The node identifier is a preprocessor token. DEVICE_DT_GET uses node information to refer to a generated device object.
- DT macros describe nodes at compile time. DEVICE_DT_GET obtains a device object only when the build provides one. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst
