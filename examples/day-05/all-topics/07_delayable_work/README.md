# Example 07: Rescheduling a delayed job

**Portable kernel example**

Show that delayed work runs in a thread and can have its deadline restarted.

**How it works**

main first schedules a one-second delay, then replaces it with a 250 ms delay after a short sleep. The system workqueue executes the handler when it can. A busy workqueue adds delay.

**Expected observation**

One handler call around 350 ms after main begins, plus timing and queue overhead.

**Try this change**

Replace reschedule with schedule. Compare how an already scheduled item responds.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/07_delayable_work -d build/day5-07
```

Then flash using `west flash -d build/day5-07`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
