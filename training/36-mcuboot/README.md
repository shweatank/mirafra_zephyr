# 36. Sysbuild, MCUboot and signed updates

TechDhaba · Prashant Soni · Zephyr v4.2.0

MCUboot verifies and selects firmware images. Sysbuild coordinates multiple images such as the bootloader and application.

## Learn
- [Editable PowerPoint](slides/TechDhaba_36_mcuboot.pptx)
- [Matching PDF](slides/TechDhaba_36_mcuboot.pdf)
- [Trainer notes and slide script](notes/trainer-notes.md)
- [Minimal application](examples/minimal/README.md)
- [Practical application](examples/practical/README.md)
- [Exercise 1](exercises/exercise-01/EXERCISE.md), [exercise 2](exercises/exercise-02/EXERCISE.md), [exercise 3](exercises/exercise-03/EXERCISE.md)
- [Separate worked solutions](solutions)
- [Official references](references.md)

## Prerequisites
Basic C. Follow the [course setup](../SETUP.md) and earlier topics in the [roadmap](../learning-roadmap.md). Target: `stm32f4_disco`. Estimated teaching plus practice: 60–120 minutes. This is a planning estimate, not measured learner time.

## Practical boundary
Factory flashing a bootloader and app does not prove OTA transfer or rollback.

## Actual verification
See the matching paths in [validation records](../VALIDATION.md). Hardware execution is not claimed. Examples and solutions include complete source even when a slide displays only a short excerpt.
