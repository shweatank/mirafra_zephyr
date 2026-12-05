# TCP and UDP sockets: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: TCP and UDP sockets



- Open with the embedded problem: A receiver assumes that one TCP read returns the complete message sent by its peer.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward a socket is an endpoint for network communication. tcp provides an ordered byte stream, while udp carries datagrams.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. A socket is an endpoint for network communication. TCP provides an ordered byte stream, while UDP carries datagrams.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 34-networking. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A receiver assumes that one TCP read returns the complete message sent by its peer.
- Use the subsequent example as evidence for one behavior at a time. A connected Wi-Fi interface still needs usable IP configuration and routing.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- An interface being administratively up does not prove link or IP readiness; wait for relevant network events. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- An IP address identifies an interface endpoint. A port selects the receiving service. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 6: Address and port

One concept at a time

- An interface being administratively up does not prove link or IP readiness; wait for relevant network events.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. TCP provides an ordered byte stream. The application supplies its own message framing.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 7: UDP datagram boundaries

One concept at a time

- Sockets expose streams or datagrams; handle short sends/receives and all error paths.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Treat EOF, timeouts and negative returns as distinct outcomes.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 8: TCP streams and framing

One concept at a time

- DNS resolves names; DHCP configures addresses; both can fail or take time independently.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A connected Wi-Fi interface still needs usable IP configuration and routing.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 9: Loopback before real networking

One concept at a time

- Wi-Fi/Ethernet link setup is board/driver-specific; use the target sample before layering application protocols.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Treat EOF, timeouts and negative returns as distinct outcomes.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 29

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- An IP address identifies an interface endpoint. A port selects the receiving service.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. UDP and TCP loopback each print match=1 and the expected sent/received byte counts.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 59

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- TCP can split or combine application writes. Loop over partial sends and use an explicit framing rule when needed.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. UDP and TCP loopback each print match=1 and the expected sent/received byte counts.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Sockets expose streams or datagrams; handle short sends/receives and all error paths.
- UDP preserves datagram boundaries, subject to receive-buffer limits and possible loss.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Treat EOF, timeouts and negative returns as distinct outcomes.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- DNS resolves names; DHCP configures addresses; both can fail or take time independently.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. UDP and TCP loopback each print match=1 and the expected sent/received byte counts.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Accumulate recv results until the agreed length arrives, EOF occurs or a timeout/error terminates the operation. A production variable-length protocol can use a bounded length prefix.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change the UDP payload to Exercise and compare the received length with sizeof(payload). The C string terminator is included because this lab transmits sizeof(payload).
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The TCP solution increases the payload beyond the server buffer. Its send and receive loops handle partial progress until the known fixed payload length completes. This lab uses a fixed-length framing agreement.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Accumulate recv results until the agreed length arrives, EOF occurs or a timeout/error terminates the operation. A production variable-length protocol can use a bounded length prefix.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. TCP provides an ordered byte stream. The application supplies its own message framing.
- Follow-up: Accumulate recv results until the agreed length arrives, EOF occurs or a timeout/error terminates the operation. A production variable-length protocol can use a bounded length prefix.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. TCP provides an ordered byte stream. The application supplies its own message framing.
- The native examples communicate over Zephyr loopback. FRDM-RW612 networking additionally needs radio firmware, association and a valid IP configuration. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst
