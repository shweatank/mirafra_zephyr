# 20. Atomics and ring buffers

TechDhaba · Prashant Soni · Zephyr v4.2.0

A ring buffer stores a bounded byte stream. Atomic operations safely update individual shared atomic values.

## Learn
- [Editable PowerPoint](slides/TechDhaba_20_atomics-ringbuffers.pptx)
- [Matching PDF](slides/TechDhaba_20_atomics-ringbuffers.pdf)
- [Trainer notes and slide script](notes/trainer-notes.md)
- [Minimal application](examples/minimal/README.md)
- [Practical application](examples/practical/README.md)
- [Exercise 1](exercises/exercise-01/EXERCISE.md), [exercise 2](exercises/exercise-02/EXERCISE.md), [exercise 3](exercises/exercise-03/EXERCISE.md)
- [Separate worked solutions](solutions)
- [Official references](references.md)

## Prerequisites
Basic C. Follow the [course setup](../SETUP.md) and earlier topics in the [roadmap](../learning-roadmap.md). Target: `native_sim/native/64`. Estimated teaching plus practice: 60–120 minutes. This is a planning estimate, not measured learner time.

## Practical boundary
A ring buffer is a stream, so read boundaries do not necessarily match message boundaries.

## Actual verification
See the matching paths in [validation records](../VALIDATION.md). Hardware execution is not claimed. Examples and solutions include complete source even when a slide displays only a short excerpt.
