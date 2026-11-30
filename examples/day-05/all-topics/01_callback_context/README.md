# Example 01: Who executes each callback?

**Portable kernel example**

Observe thread context and timer interrupt context without printing in the ISR.

**How it works**

main starts a one-shot timer. The expiry callback records its context and submits a work item. The workqueue thread records its own context and signals main. The semaphore orders the writes before main reads them.

**Expected observation**

main reports 0, timer expiry reports 1, and the work handler reports 0.

**Try this change**

Put breakpoints in all three functions. Identify the active execution context and call stack.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/01_callback_context -d build/day5-01
```

Then flash using `west flash -d build/day5-01`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
