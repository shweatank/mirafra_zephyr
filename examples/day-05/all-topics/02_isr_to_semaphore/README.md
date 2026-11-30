# Example 02: A short ISR wakes a thread

**Portable kernel example**

Use the Day 4 semaphore to connect timer ISR context to thread processing.

**How it works**

The timer expiry gives a token. main waits for it, then processes the notification. A binary semaphore stores at most one pending token.

**Expected observation**

Six worker reports, approximately one every 250 ms under light load.

**Try this change**

Add k_msleep(1000) after each report. Explain why multiple timer expiries can combine into one pending token.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/02_isr_to_semaphore -d build/day5-02
```

Then flash using `west flash -d build/day5-02`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
