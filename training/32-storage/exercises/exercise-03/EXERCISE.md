# Exercise 3: Debug or design

## Objective
A write loop stores unchanged data continuously. Add change detection and an explicit save policy.

## Prerequisites and hardware
Complete the lesson and read `starter/README.md`. Target: `native_sim/native/64` on Zephyr v4.2.0. No physical hardware is required for the native route.

## Starting files
Use the complete application in `starter/`. Build that path, rather than modifying the separate lesson example. Read `src/main.c`, `prj.conf`, CMake and any overlay before editing.

## Required behavior
A write loop stores unchanged data continuously. Add change detection and an explicit save policy.

## Steps
1. Build and observe the unchanged starter. Record its output or build artifacts.
2. Predict the effect of the requested change or identify the design failure.
3. Make the smallest relevant change. Rebuild with an isolated output folder.
4. Compare the observed result with the prediction and explain any difference.

## Hint
settings separates named configuration from the chosen persistence backend. Register a handler before loading.

## Expected observation
NVS increments its stored count on each run with the same backing file. Settings first saves 31000 and later loads it.
After your change, explain precisely which part of this baseline observation changes. Design-only tasks require the corrected execution or ownership sequence.

## Acceptance criteria
- The project builds for its stated target, or the requested deliberate configuration failure is reproduced and explained.
- Evidence directly answers the requested task and includes the actual board, revision and command.
- Every introduced resource has a clear owner and lifetime.
- Error paths remain bounded and observable.

## Review questions
Does CONFIG_NVS=y choose a safe partition automatically?

How would you distinguish a build success from proof of the requested runtime behavior?

Write your answer before opening the separate `solutions/exercise-03` folder.
