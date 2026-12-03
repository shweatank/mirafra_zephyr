# Queue + zbus sensor node
Class B/D: integration specification, not a claimed completed combined product.

## Components
- projects/05_msgq
- projects/06_zbus
- projects/08_i2c
- projects/30_sensor_capstone

## Objective
Integrate independently understood components behind explicit contracts. See Module 24 for corresponding topic examples.

## Implementation sequence
1. Build and execute every baseline component on its own documented target.
2. Define typed input/output records, execution context, buffer ownership and failure policy.
3. Add one adapter at a time; resolve Kconfig, DTS, memory layout and stack requirements.
4. Inject sensor/link/storage failures; capture actual observations.
5. Add regression tests before adding the next component.

## Acceptance criteria
Validate seq ordering, invalid samples, queue overload and reconnection.
Save configuration, wiring/partitions, logs, test output and measured evidence. No success is implied merely by compiling an aggregate application.
