# Example 15: UART interrupt-driven receive

**Hardware UART**

Drain the RX FIFO in the callback and copy bytes to a thread.

**How it works**

The callback updates IRQ status, drains RX in bounded FIFO chunks, and puts bytes into a fixed-size message queue without waiting. main echoes bytes. Drops appear on a one-second idle timeout.

**Expected observation**

Echoed input with a reported drop count after an idle interval.

**Try this change**

Send a long burst and compare producer throughput with consumer throughput. Configure hardware flow control only if both ends and the driver support it.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/15_uart_irq_receive -d build/day5-15
```

Then flash using `west flash -d build/day5-15`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
