# 24. I2C and sensor communication

TechDhaba · Prashant Soni · Zephyr v4.2.0

I2C lets a controller address devices on shared clock and data lines. The device protocol defines which bytes to transfer.

## Learn
- [Editable PowerPoint](slides/TechDhaba_24_i2c.pptx)
- [Matching PDF](slides/TechDhaba_24_i2c.pdf)
- [Trainer notes and slide script](notes/trainer-notes.md)
- [Minimal application](examples/minimal/README.md)
- [Practical application](examples/practical/README.md)
- [Exercise 1](exercises/exercise-01/EXERCISE.md), [exercise 2](exercises/exercise-02/EXERCISE.md), [exercise 3](exercises/exercise-03/EXERCISE.md)
- [Separate worked solutions](solutions)
- [Official references](references.md)

## Prerequisites
Basic C. Follow the [course setup](../SETUP.md) and earlier topics in the [roadmap](../learning-roadmap.md). Target: `stm32f4_disco`. Estimated teaching plus practice: 60–120 minutes. This is a planning estimate, not measured learner time.

## Practical boundary
The supplied STM32 lab uses I2C1 PB6/PB9 and an external TMP102 at 0x48.

## Actual verification
See the matching paths in [validation records](../VALIDATION.md). Hardware execution is not claimed. Examples and solutions include complete source even when a slide displays only a short excerpt.
