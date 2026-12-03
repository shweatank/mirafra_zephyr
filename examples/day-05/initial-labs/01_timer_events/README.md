# Lab 1: Timer events

Objective: observe a timer callback handing copied records to a thread.

Build inside an initialized Zephyr 4.2 workspace:

```sh
west build -p always -b native_sim/native/64 01_timer_events -d build/day5-timer
west build -d build/day5-timer -t run
```

Use your supported hardware target instead of native_sim/native/64 if preferred.
The native simulator needs a compatible Linux host toolchain. macOS users can use
an appropriate Linux environment or build for a physical board.

Expected: 20 sequential records, about 250 ms apart, usually no drops. Worker
delay is an observed software interval, not a measurement of external IRQ latency.

Experiment: set TIMER_MS to 10 and WORKER_MS to 100. Expect queue overflow and
sequence gaps. Increasing queue depth only absorbs finite bursts.
