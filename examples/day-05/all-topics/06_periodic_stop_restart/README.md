# Example 06: Periodic timers, stop and restart

**Portable kernel example**

Observe the difference between initial duration and repeat period.

**How it works**

The first expiry follows about 100 ms after each start. Later expiries follow the 300 ms period. Stop removes future expiry scheduling. A new start resets status and starts a fresh duration.

**Expected observation**

Two groups of three reports, separated by the stop interval.

**Try this change**

Make printing or processing slower than the timer period. Explain why a status read can report multiple expirations.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/06_periodic_stop_restart -d build/day5-06
```

Then flash using `west flash -d build/day5-06`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
