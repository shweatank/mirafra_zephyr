# 22. UART polling and interrupt I/O

TechDhaba · Prashant Soni · Zephyr v4.2.0

UART sends serial bytes. Polling checks readiness directly, while interrupt I/O reacts when the peripheral needs attention.

## Learn
- [Editable PowerPoint](slides/TechDhaba_22_uart-poll-irq.pptx)
- [Matching PDF](slides/TechDhaba_22_uart-poll-irq.pdf)
- [Trainer notes and slide script](notes/trainer-notes.md)
- [Minimal application](examples/minimal/README.md)
- [Practical application](examples/practical/README.md)
- [Exercise 1](exercises/exercise-01/EXERCISE.md), [exercise 2](exercises/exercise-02/EXERCISE.md), [exercise 3](exercises/exercise-03/EXERCISE.md)
- [Separate worked solutions](solutions)
- [Official references](references.md)

## Prerequisites
Basic C. Follow the [course setup](../SETUP.md) and earlier topics in the [roadmap](../learning-roadmap.md). Target: `stm32f4_disco`. Estimated teaching plus practice: 60–120 minutes. This is a planning estimate, not measured learner time.

## Practical boundary
Do not attach RS-232 voltage levels to STM32 TTL pins.

## Actual verification
See the matching paths in [validation records](../VALIDATION.md). Hardware execution is not claimed. Examples and solutions include complete source even when a slide displays only a short excerpt.
