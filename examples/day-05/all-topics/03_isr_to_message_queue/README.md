# Example 03: Copied event records and timestamps

**Portable kernel example**

Preserve a sequence and timestamp for each accepted event.

**How it works**

The expiry callback creates a small local record and puts a copy into a message queue with K_NO_WAIT. main receives a copy. The atomic drop count records rejected puts. No pointer to the callback local record escapes.

**Expected observation**

Twenty records with sequence numbers and timestamps. A quiet system usually has no drops.

**Try this change**

Compare the timestamp saved by the callback with main receive time. This interval includes scheduling delay, not external interrupt detection latency.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/03_isr_to_message_queue -d build/day5-03
```

Then flash using `west flash -d build/day5-03`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
