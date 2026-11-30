# Example 14: UART polled input and output

**Hardware UART**

Echo bytes using uart_poll_in and uart_poll_out.

**How it works**

The application checks one byte. If none is ready it sleeps briefly. A received byte is echoed with blocking polled output. The provided alias overlay is a template requiring a real controller.

**Expected observation**

A terminal connected to uartlab receives its typed bytes back.

**Try this change**

Disable terminal local echo. Compare slow typing with pasted bursts and explain receive overrun risk.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/14_uart_polling -d build/day5-14
```

Then flash using `west flash -d build/day5-14`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
