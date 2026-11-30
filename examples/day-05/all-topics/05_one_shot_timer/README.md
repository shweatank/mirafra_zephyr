# Example 05: A one-shot timer and status synchronization

**Portable kernel example**

Explain first delay, zero period, and reading the timer expiry count.

**How it works**

main blocks on timer status. One expiry wakes it. A zero period makes the timer stop automatically. Reading timer status consumes the reported expiry count.

**Expected observation**

First count is 1, then the later status read is 0.

**Try this change**

Change the zero period to K_MSEC(200) and compare the behavior.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/05_one_shot_timer -d build/day5-05
```

Then flash using `west flash -d build/day5-05`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
