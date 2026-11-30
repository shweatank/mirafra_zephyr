# Example 12: A button callback signals a worker

**Hardware GPIO**

Register a persistent GPIO callback before enabling the interrupt source.

**How it works**

The GPIO driver owns its IRQ and invokes the callback. The callback gives a binary semaphore. main handles the signal in thread context. This initial version deliberately has no debounce.

**Expected observation**

Active edges wake the worker. Contact bounce may produce extra observations and some signals may merge.

**Try this change**

Compare active-edge and both-edge modes. Then run Example 13 to add a debounce policy.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/12_gpio_callback_signal -d build/day5-12
```

Then flash using `west flash -d build/day5-12`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
