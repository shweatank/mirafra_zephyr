# Exercise 3: Debug or design

## Objective
Remove the loopback wire and explain why received bytes no longer prove the transmitted payload.

## Prerequisites and hardware
Complete the lesson and read `starter/README.md`. Target: `stm32f4_disco` on Zephyr v4.2.0. Use the physical connections in the starter guide.

## Starting files
Use the complete application in `starter/`. Build that path, rather than modifying the separate lesson example. Read `src/main.c`, `prj.conf`, CMake and any overlay before editing.

## Required behavior
Remove the loopback wire and explain why received bytes no longer prove the transmitted payload.

## Steps
1. Build and observe the unchanged starter. Record its output or build artifacts.
2. Predict the effect of the requested change or identify the design failure.
3. Make the smallest relevant change. Rebuild with an isolated output folder.
4. Compare the observed result with the prediction and explain any difference.

## Hint
Keep chip select asserted for the transaction length required by the device. Check controller support for advanced CS behavior.

## Expected observation
The wired PC3-PC2 loopback returns match=1. The practical app reports the first mismatched byte if comparison fails.
After your change, explain precisely which part of this baseline observation changes. Design-only tasks require the corrected execution or ownership sequence.

## Acceptance criteria
- The project builds for its stated target, or the requested deliberate configuration failure is reproduced and explained.
- Evidence directly answers the requested task and includes the actual board, revision and command.
- Every introduced resource has a clear owner and lifetime.
- Error paths remain bounded and observable.

## Review questions
Why does an SPI read often transmit dummy bytes?

How would you distinguish a build success from proof of the requested runtime behavior?

Write your answer before opening the separate `solutions/exercise-03` folder.
