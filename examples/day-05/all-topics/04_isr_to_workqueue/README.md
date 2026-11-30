# Example 04: Offloading with a separate event count

**Portable kernel example**

Separate event counting from a coalescing work item.

**How it works**

Each expiry increments pending and requests the same persistent work item. The handler atomically takes the pending count. Work requests can combine while the counter preserves the number represented by a batch. Keep the system workqueue handler brief.

**Expected observation**

Several batches and zero remaining pending events in the normal single-CPU demonstration.

**Try this change**

Shorten the timer period. Compare work-handler invocations with events per batch. For SMP shutdown, add explicit synchronization with any in-flight producer callback.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/04_isr_to_workqueue -d build/day5-04
```

Then flash using `west flash -d build/day5-04`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
