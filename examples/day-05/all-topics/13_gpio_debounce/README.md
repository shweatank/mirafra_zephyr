# Example 13: Delayed-work debounce with an edge-generation check

**Hardware GPIO**

Accept a state only after a quiet interval in the observed callback stream.

**How it works**

Each observed edge stores a timestamp and increments generation under a short spinlock. The delayed handler checks the interval, reads GPIO outside the lock, then rejects its sample if a new edge arrived during the read. Reporting occurs outside the lock. This concerns observed edges, not a proof about unobserved physical transitions.

**Expected observation**

Stable press and release reports with fewer accepted states than raw bounce edges.

**Try this change**

Vary QUIET_MS after measuring the switch. Add a raw edge counter and compare. The generation comparison assumes fewer than 2^32 edges during one check.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/13_gpio_debounce -d build/day5-13
```

Then flash using `west flash -d build/day5-13`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
