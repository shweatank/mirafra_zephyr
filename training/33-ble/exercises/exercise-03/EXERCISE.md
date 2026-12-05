# Exercise 3: Debug or design

## Objective
The link connects but no notifications arrive. Check CCC, characteristic properties and return codes.

## Prerequisites and hardware
Complete the lesson and read `starter/README.md`. Target: `frdm_rw612` on Zephyr v4.2.0. Use the physical connections in the starter guide.

## Starting files
Use the complete application in `starter/`. Build that path, rather than modifying the separate lesson example. Read `src/main.c`, `prj.conf`, CMake and any overlay before editing.

## Required behavior
The link connects but no notifications arrive. Check CCC, characteristic properties and return codes.

## Steps
1. Build and observe the unchanged starter. Record its output or build artifacts.
2. Predict the effect of the requested change or identify the design failure.
3. Make the smallest relevant change. Rebuild with an isolated output folder.
4. Compare the observed result with the prediction and explain any difference.

## Hint
The client enables notifications through the CCC descriptor. Pairing and encryption require their own configured policy.

## Expected observation
The client sees the advertised name. After subscribing, it receives four-byte little-endian counter notifications.
After your change, explain precisely which part of this baseline observation changes. Design-only tasks require the corrected execution or ownership sequence.

## Acceptance criteria
- The project builds for its stated target, or the requested deliberate configuration failure is reproduced and explained.
- Evidence directly answers the requested task and includes the actual board, revision and command.
- Every introduced resource has a clear owner and lifetime.
- Error paths remain bounded and observable.

## Review questions
Does a successful BLE connection mean the client subscribed to notifications?

How would you distinguish a build success from proof of the requested runtime behavior?

Write your answer before opening the separate `solutions/exercise-03` folder.
