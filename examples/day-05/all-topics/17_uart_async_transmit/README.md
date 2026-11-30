# Example 17: Async TX completion and abort handling

**Hardware UART async**

Keep a transmit buffer valid until the driver reports completion or abort.

**How it works**

main submits one persistent RAM buffer and waits. The callback records the byte count and final status, then signals. On a timeout main requests abort and waits for its event. The buffer remains static even if no terminal event arrives.

**Expected observation**

A TX_DONE event on a supported controller, or a clear setup/transfer/abort error path.

**Try this change**

The buffer is already in static RAM. Verify that its exact RAM region is DMA-accessible for the chosen controller, and check alignment and cache requirements before hardware use.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/17_uart_async_transmit -d build/day5-17
```

Then flash using `west flash -d build/day5-17`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
