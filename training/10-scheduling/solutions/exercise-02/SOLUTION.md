# Exercise 2: worked solution

## Task
Compare a bounded cooperative CPU burst with the preemptive version.

## Reasoning
A cooperative thread keeps the CPU until it becomes unready or yields to an eligible peer or higher-priority thread. Interrupts can still occur.

Do not use a printed order as a proof of worst-case response time.

## Reference behavior
The logs show the bounded worker burst and main ticks. Compare order and delays between cooperative and preemptive variants.

## Concrete answer and verification
Build both provided variants. The practical worker uses K_PRIO_COOP(0) and performs a bounded 20 ms CPU burst. The native timing model may not reproduce MCU preemption timing, so confirm the scheduling conclusion on a physical target or architecture-appropriate emulator.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Do not use a printed order as a proof of worst-case response time. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
