# Example 08: Measuring a software handoff delay

**Portable kernel example**

Measure callback-to-thread delay without claiming physical IRQ latency.

**How it works**

A one-shot producer writes the cycle count and signals. main subtracts using unsigned arithmetic, which handles one 32-bit wrap for a suitably short interval. No second producer can overwrite the timestamp.

**Expected observation**

A target-dependent cycle and microsecond interval. It may round to zero on some counters.

**Try this change**

Add a more urgent worker. Observe the scheduling contribution. Counter frequency changes and long intervals require a more careful measurement method.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/08_timestamp_worker_delay -d build/day5-08
```

Then flash using `west flash -d build/day5-08`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
