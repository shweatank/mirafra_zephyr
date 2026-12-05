# Exercise 1: Understand

## Objective
Change the worker sleep interval and identify its output.

## Prerequisites and hardware
Complete the lesson and read `starter/README.md`. Target: `native_sim/native/64` on Zephyr v4.2.0. No physical hardware is required for the native route.

## Starting files
Use the complete application in `starter/`. Build that path, rather than modifying the separate lesson example. Read `src/main.c`, `prj.conf`, CMake and any overlay before editing.

## Required behavior
Change the worker sleep interval and identify its output.

## Steps
1. Build and observe the unchanged starter. Record its output or build artifacts.
2. Predict the effect of the requested change or identify the design failure.
3. Make the smallest relevant change. Rebuild with an isolated output folder.
4. Compare the observed result with the prediction and explain any difference.

## Hint
A ready thread can run. A blocked thread waits for a condition or timeout.

## Expected observation
The static app prints worker and main messages. The dynamic app joins its worker and prints result=42.
After your change, explain precisely which part of this baseline observation changes. Design-only tasks require the corrected execution or ownership sequence.

## Acceptance criteria
- The project builds for its stated target, or the requested deliberate configuration failure is reproduced and explained.
- Evidence directly answers the requested task and includes the actual board, revision and command.
- Every introduced resource has a clear owner and lifetime.
- Error paths remain bounded and observable.

## Review questions
Can a worker keep using main local data after main returns?

How would you distinguish a build success from proof of the requested runtime behavior?

Write your answer before opening the separate `solutions/exercise-01` folder.
