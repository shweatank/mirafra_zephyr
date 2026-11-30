# Example 16: UART TX FIFO progress and interrupt shutdown

**Hardware UART**

Handle a partial uart_fifo_fill result and disable idle TX interrupts.

**How it works**

A static message stays valid. The callback advances offset by the accepted count. It disables TX-ready interrupts when all bytes are accepted or an error occurs. The completion signal means queued to hardware, not a guarantee that the last stop bit has left the pin.

**Expected observation**

One message on the lab UART, with no continuous empty TX-ready interrupt loop.

**Try this change**

Inspect offset in the callback. Do not assume uart_fifo_fill accepts the full message. Extend to a producer queue only after defining buffer ownership.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/16_uart_irq_transmit -d build/day5-16
```

Then flash using `west flash -d build/day5-16`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
