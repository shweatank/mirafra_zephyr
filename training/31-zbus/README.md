# 31. zbus channels and observers

TechDhaba · Prashant Soni · Zephyr v4.2.0

zbus shares typed channel messages with registered observers. Observer type affects context and message retention.

## Learn
- [Editable PowerPoint](slides/TechDhaba_31_zbus.pptx)
- [Matching PDF](slides/TechDhaba_31_zbus.pdf)
- [Trainer notes and slide script](notes/trainer-notes.md)
- [Minimal application](examples/minimal/README.md)
- [Practical application](examples/practical/README.md)
- [Exercise 1](exercises/exercise-01/EXERCISE.md), [exercise 2](exercises/exercise-02/EXERCISE.md), [exercise 3](exercises/exercise-03/EXERCISE.md)
- [Separate worked solutions](solutions)
- [Official references](references.md)

## Prerequisites
Basic C. Follow the [course setup](../SETUP.md) and earlier topics in the [roadmap](../learning-roadmap.md). Target: `native_sim/native/64`. Estimated teaching plus practice: 60–120 minutes. This is a planning estimate, not measured learner time.

## Practical boundary
A subscriber notification does not necessarily preserve a historical snapshot.

## Actual verification
For an additional complete subscriber example, see the preserved [zbus message-subscriber lab](../../examples/comprehensive/upstream_labs/zbus_message/LAB.md) and its reference source. Its runtime status is separate from this topic's recorded listener examples.

See the matching paths in [validation records](../VALIDATION.md). Hardware execution is not claimed. Examples and solutions include complete source even when a slide displays only a short excerpt.
