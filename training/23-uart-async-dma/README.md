# 23. UART async API and DMA buffers

TechDhaba · Prashant Soni · Zephyr v4.2.0

The asynchronous UART API reports progress through events. A driver may use DMA where the hardware and driver support it.

## Learn
- [Editable PowerPoint](slides/TechDhaba_23_uart-async-dma.pptx)
- [Matching PDF](slides/TechDhaba_23_uart-async-dma.pdf)
- [Trainer notes and slide script](notes/trainer-notes.md)
- [Minimal application](examples/minimal/README.md)
- [Practical application](examples/practical/README.md)
- [Exercise 1](exercises/exercise-01/EXERCISE.md), [exercise 2](exercises/exercise-02/EXERCISE.md), [exercise 3](exercises/exercise-03/EXERCISE.md)
- [Separate worked solutions](solutions)
- [Official references](references.md)

## Prerequisites
Basic C. Follow the [course setup](../SETUP.md) and earlier topics in the [roadmap](../learning-roadmap.md). Target: `stm32f4_disco`. Estimated teaching plus practice: 60–120 minutes. This is a planning estimate, not measured learner time.

## Practical boundary
Do not enable competing interrupt and asynchronous ownership on one peripheral.

## Actual verification
See the matching paths in [validation records](../VALIDATION.md). Hardware execution is not claimed. Examples and solutions include complete source even when a slide displays only a short excerpt.
