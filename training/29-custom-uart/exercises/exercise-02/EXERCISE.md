# Exercise 2: Apply

## Objective
Compare two supported baud rates and calculate the divisor and estimated error.

## Prerequisites and hardware
Complete the lesson and read `starter/README.md`. Target: `stm32f4_disco` on Zephyr v4.2.0. Use the physical connections in the starter guide.

## Starting files
Use the complete application in `starter/`. Build that path, rather than modifying the separate lesson example. Read `src/main.c`, `prj.conf`, CMake and any overlay before editing.

## Required behavior
Compare two supported baud rates and calculate the divisor and estimated error.

## Steps
1. Build and observe the unchanged starter. Record its output or build artifacts.
2. Predict the effect of the requested change or identify the design failure.
3. Make the smallest relevant change. Rebuild with an isolated output folder.
4. Compare the observed result with the prediction and explain any difference.

## Hint
For this driver OVER8 is zero. BRR approximates peripheral clock divided by baud, subject to divisor range and error checks.

## Expected observation
The echo lab returns input. The PA2-PA3 loopback lab validates its transmitted pattern through the private API.
After your change, explain precisely which part of this baseline observation changes. Design-only tasks require the corrected execution or ownership sequence.

## Acceptance criteria
- The project builds for its stated target, or the requested deliberate configuration failure is reproduced and explained.
- Evidence directly answers the requested task and includes the actual board, revision and command.
- Every introduced resource has a clear owner and lifetime.
- Error paths remain bounded and observable.

## Review questions
Can we label this private API as a complete Zephyr UART subsystem driver?

How would you distinguish a build success from proof of the requested runtime behavior?

Write your answer before opening the separate `solutions/exercise-02` folder.
