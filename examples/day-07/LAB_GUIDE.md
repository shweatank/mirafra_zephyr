# TechDhaba Day 7 practical labs

## Lab 1 — install a signed baseline

1. Follow SETUP.md to create a release-pinned v4.2.0 workspace and local ECDSA key.
2. Build application 01 v1 with sysbuild. Inspect both domain `.config` files,
   `domains.yaml`, generated DTS, image size and signing key choice.
3. Flash the initial bootloader/application pair. Record MCUboot and app logs.
4. Verify image confirmation after the five-second local gate.

Deliver: versions, board, image digest, layout, boot log and confirmation state.
Never include the private key in your evidence or repository.

## Lab 2 — confirm and recover

1. Build v2 with the same key and upload its signed binary over encrypted SMP BLE.
2. Request a test boot and reset. Observe unconfirmed → confirmed after health.
3. Reset again and show v2 remains installed.
4. Build v3 with `--fail-health`, upload in test mode and observe its deliberate
   reset and return to the prior confirmed image.
5. Run `image_negative_tests.py` against a built candidate. It locally checks
   that a modified payload and a different signing key are rejected.
6. Interrupt an upload before completion, reconnect and inspect image state.
   Capture logs; never assume partially staged bytes are bootable.

Deliver: image state at every reset and evidence for both recovery and rejection.
Revert requires swap/test support and a later reset. It is separate from a
configured policy that prevents unauthorized downgrades.

## Lab 3 — sensing, retained settings and telemetry

1. Run application 02 in native_sim; trace each queue and its one owner.
2. Run application 08 twice with the same simulated flash file. Show the retained
   sampling period. Explain schema/range checks and the exclusive partition.
3. Build 03 for RW612. Verify readiness and real P3T1755 readings.
4. Run 09 on a supported BLE board. Pair, enable notifications, decode eight bytes
   using `tools/decode_telemetry.py HEX_BYTES` and test disconnect/reconnect.
5. Build 02 with `real-sensor.conf;persistent-ble.conf` for the RW612 integration
   target. Verify sensor, BLE controller and flash support independently first.
6. Extend the storage worker with a validated settings-command queue if runtime
   configuration changes are required. Update a locked snapshot instead of
   mutating the baseline's read-only `config` structure from multiple threads.

Deliver: data-flow drawing, raw/decoded payload, restored config and error counts.

## Lab 4 — fault injection and power coordination

1. Rebuild 02 with `-- -DEXTRA_CONF_FILE=fault.conf`. Run at least 30 simulated
   seconds and show `lost_telemetry` rises while queues stay bounded.
2. Temporarily disconnect a real sensor or use an invalid address in a disposable
   hardware overlay. Confirm read errors do not become valid temperatures.
3. Corrupt a disposable stored schema record using a controlled test write; show
   defaults or migration are used. Do not erase the active bootloader or slots.
4. Run 06/07 on a driver supporting async I/O. Explain why a wait timeout leaves
   buffers owned. A permanently stuck driver needs its own safe cancel/reset path.
5. Run 11 and count balanced virtual suspend/resume actions. This is not a current
   measurement. Measure the real board independently after configuring its PM.
6. Run 14 and show the storage thread waits for the simulated update owner.
   Integrate equivalent ownership in every real image and NVS writer before
   claiming that MCUmgr and NVS cannot overlap.

Deliver: fault trigger, expected result, observed result and the recovery action.

## Lab 5 — MPU extension

1. Build 12 for a userspace-capable Cortex-M target and show shared-memory access.
2. Explain the distinction between memory-domain access and semaphore permission.
3. Rebuild with `fault.conf`; observe the deliberately forbidden write fault.
4. Debug the user thread's PC and fault registers. Restore the passing build.

Deliver: allowed/forbidden addresses, domain membership, object grant and log.

## Final capstone hand-in

Provide source, exact build command, pinned manifest, board/wiring, version and
image state, schema/wire-format description, failure evidence and known limits.
Join the monitor and OTA app only after defining a bounded health gate, real
update lifecycle hooks, exclusive flash ownership and PM constraints. A mutex in
an isolated demonstration does not automatically coordinate unrelated drivers.
