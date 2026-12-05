# Ztest and Twister: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Ztest and Twister



- Open with the embedded problem: A calculation works for normal values but fails at a threshold boundary.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward ztest executes test cases inside a zephyr test application. twister selects, builds and runs configured test scenarios.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. Ztest executes test cases inside a Zephyr test application. Twister selects, builds and runs configured test scenarios.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 37-testing. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A calculation works for normal values but fails at a threshold boundary.
- Use the subsequent example as evidence for one behavior at a time. A mocked register test cannot prove an electrical waveform or real interrupt latency.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Pure functions can be tested without peripherals; adapters isolate hardware-dependent I/O. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Make expected behavior explicit, including boundaries and error returns. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 6: Write independent expectations

One concept at a time

- Pure functions can be tested without peripherals; adapters isolate hardware-dependent I/O.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- It discovers scenarios and manages selection, configuration, builds and execution across platforms and test configurations.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 7: Separate policy from hardware

One concept at a time

- ztest suites organize cases and setup/teardown fixtures; choose isolation per test or per suite deliberately.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Avoid tests that simply repeat the implementation formula without an independent expected result.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 8: Declare scenarios and suites

One concept at a time

- Fakes provide controlled dependencies and error injection; assert behavior instead of implementation details.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A mocked register test cannot prove an electrical waveform or real interrupt latency.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 9: Build evidence and run evidence

One concept at a time

- Twister reads testcase.yaml/sample.yaml metadata and selects supported platforms and harnesses.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Avoid tests that simply repeat the implementation formula without an independent expected result.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 3

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Make expected behavior explicit, including boundaries and error returns.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal Ztest suite passes three boundary cases. The practical suite passes six policy cases.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 4

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- A testcase.yaml describes scenarios and platform selection. ZTEST_SUITE groups test cases.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal Ztest suite passes three boundary cases. The practical suite passes six policy cases.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- ztest suites organize cases and setup/teardown fixtures; choose isolation per test or per suite deliberately.
- Keep pure policy logic separate from hardware access so useful behavior can be exercised without a board.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Avoid tests that simply repeat the implementation formula without an independent expected result.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Fakes provide controlled dependencies and error injection; assert behavior instead of implementation details.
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

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The minimal Ztest suite passes three boundary cases. The practical suite passes six policy cases.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Report compile-only as built, simulator runtime as simulator-tested and physical execution as hardware-tested. Keep the exact command and test report for each claim.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The minimal suite checks 29999, 30000 and 30001 against a 30000 threshold. Add the boundary assertion before changing implementation. All three expectations come from the stated inclusive threshold rule.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The practical suite checks a NULL output pointer, invalid threshold with unchanged output, and recovery on the next valid call. All six runtime cases must pass.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Report compile-only as built, simulator runtime as simulator-tested and physical execution as hardware-tested. Keep the exact command and test report for each claim.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: It discovers scenarios and manages selection, configuration, builds and execution across platforms and test configurations.
- Follow-up: Report compile-only as built, simulator runtime as simulator-tested and physical execution as hardware-tested. Keep the exact command and test report for each claim.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. It discovers scenarios and manages selection, configuration, builds and execution across platforms and test configurations.
- Record the exact command and report. A successful build is different from a passing runtime test. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst
