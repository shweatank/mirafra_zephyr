# 25. SPI transfers and chip select

TechDhaba · Prashant Soni · Zephyr v4.2.0

SPI shifts bits between a controller and peripheral using a clock and a device-select signal.

## Learn
- [Editable PowerPoint](slides/TechDhaba_25_spi.pptx)
- [Matching PDF](slides/TechDhaba_25_spi.pdf)
- [Trainer notes and slide script](notes/trainer-notes.md)
- [Minimal application](examples/minimal/README.md)
- [Practical application](examples/practical/README.md)
- [Exercise 1](exercises/exercise-01/EXERCISE.md), [exercise 2](exercises/exercise-02/EXERCISE.md), [exercise 3](exercises/exercise-03/EXERCISE.md)
- [Separate worked solutions](solutions)
- [Official references](references.md)

## Prerequisites
Basic C. Follow the [course setup](../SETUP.md) and earlier topics in the [roadmap](../learning-roadmap.md). Target: `stm32f4_disco`. Estimated teaching plus practice: 60–120 minutes. This is a planning estimate, not measured learner time.

## Practical boundary
SPI loopback does not prove communication with a real external peripheral.

## Actual verification
See the matching paths in [validation records](../VALIDATION.md). Hardware execution is not claimed. Examples and solutions include complete source even when a slide displays only a short excerpt.
