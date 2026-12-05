# Bluetooth LE, GAP and GATT: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Bluetooth LE, GAP and GATT



- Open with the embedded problem: Two devices can see advertisements but still cannot exchange application data.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward gap manages discovery and connection roles. gatt organizes application data as services and characteristics.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. GAP manages discovery and connection roles. GATT organizes application data as services and characteristics.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 33-ble. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. Two devices can see advertisements but still cannot exchange application data.
- Use the subsequent example as evidence for one behavior at a time. A notification is not an application-level acknowledgement.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- GAP controls discovery and connections; GATT organizes application attributes and access operations. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Advertising exposes discovery information. Connecting creates a link but does not automatically enable notifications. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 6: Discovery and connection

One concept at a time

- GAP controls discovery and connections; GATT organizes application attributes and access operations.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. The client must enable the characteristic's CCC notification setting.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 7: Services and characteristics

One concept at a time

- Advertisements expose limited discovery data; scanning and connection creation are distinct procedures.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Do not assume connection automatically restarts advertising after a disconnect. Implement and test recovery.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 8: Subscription and security

One concept at a time

- Central initiates a connection; peripheral advertises connectably; roles do not decide every GATT client/server behavior.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A notification is not an application-level acknowledgement.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 9: The FRDM-RW612 radio setup

One concept at a time

- Services group characteristics; descriptors such as CCC configure client behavior.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Do not assume connection automatically restarts advertising after a disconnect. Implement and test recovery.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 6

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Advertising exposes discovery information. Connecting creates a link but does not automatically enable notifications.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The client sees the advertised name. After subscribing, it receives four-byte little-endian counter notifications.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 34

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- The client enables notifications through the CCC descriptor. Pairing and encryption require their own configured policy.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The client sees the advertised name. After subscribing, it receives four-byte little-endian counter notifications.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Advertisements expose limited discovery data; scanning and connection creation are distinct procedures.
- A GATT service groups related characteristics. A characteristic declares properties and access permissions.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Do not assume connection automatically restarts advertising after a disconnect. Implement and test recovery.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Central initiates a connection; peripheral advertises connectably; roles do not decide every GATT client/server behavior.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 14: Build and run the example

Target: frdm_rw612. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- This route requires hardware or the additional QEMU/MCUboot dependencies. No physical-board execution is claimed.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The client sees the advertised name. After subscribing, it receives four-byte little-endian counter notifications.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Inspect characteristic properties, CCC writes, client subscription status and bt_gatt_notify return. Connection alone does not subscribe or confirm application receipt.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change CONFIG_BT_DEVICE_NAME to TechDhaba-Exercise. Scan again and distinguish a cached client name from the current advertising content.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Enable the CCC notification setting on the counter characteristic. Decode exactly four bytes in little-endian order. Handle notify errors before subscription as normal expected state.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Inspect characteristic properties, CCC writes, client subscription status and bt_gatt_notify return. Connection alone does not subscribe or confirm application receipt.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. The client must enable the characteristic's CCC notification setting.
- Follow-up: Inspect characteristic properties, CCC writes, client subscription status and bt_gatt_notify return. Connection alone does not subscribe or confirm application receipt.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. The client must enable the characteristic's CCC notification setting.
- FRDM-RW612 requires the matching hal_nxp revision and radio blobs from its versioned board instructions. STM32F407 Discovery has no built-in BLE radio. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst
