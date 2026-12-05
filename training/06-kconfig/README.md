# 06. Kconfig and prj.conf

TechDhaba · Prashant Soni · Zephyr v4.2.0

Kconfig defines available software choices and their rules. Configuration fragments request values for those choices.

## Learn
- [Editable PowerPoint](slides/TechDhaba_06_kconfig.pptx)
- [Matching PDF](slides/TechDhaba_06_kconfig.pdf)
- [Trainer notes and slide script](notes/trainer-notes.md)
- [Minimal application](examples/minimal/README.md)
- [Practical application](examples/practical/README.md)
- [Exercise 1](exercises/exercise-01/EXERCISE.md), [exercise 2](exercises/exercise-02/EXERCISE.md), [exercise 3](exercises/exercise-03/EXERCISE.md)
- [Separate worked solutions](solutions)
- [Official references](references.md)

## Prerequisites
Basic C. Follow the [course setup](../SETUP.md) and earlier topics in the [roadmap](../learning-roadmap.md). Target: `native_sim/native/64`. Estimated teaching plus practice: 60–120 minutes. This is a planning estimate, not measured learner time.

## Practical boundary
CONFIG_ names in C come from generated configuration. Do not invent undefined symbols in prj.conf.

## Actual verification
See the matching paths in [validation records](../VALIDATION.md). Hardware execution is not claimed. Examples and solutions include complete source even when a slide displays only a short excerpt.
