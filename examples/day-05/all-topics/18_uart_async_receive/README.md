# Example 18: Async RX double buffers and copied chunks

**Hardware UART async**

Track driver ownership independently from the worker queue and honor RX offsets.

**How it works**

A protected bit mask tracks two driver-owned buffers. The callback copies the exact RX_RDY range into independent queue records. A buffer becomes reusable only on RX_BUF_RELEASED. RX_BUF_REQUEST receives a claimed free buffer. Calls into the UART driver happen outside the pool lock. RX_DISABLED asks main to restart. The queue can drop bytes under overload and records that loss.

**Expected observation**

Hex output on the separate console for bytes arriving at uartlab. Buffer release and replenishment allow continuous reception when the consumer keeps up.

**Try this change**

Send data spanning more than 256 bytes. Reduce queue depth or delay the consumer. Check drops, released-buffer reuse and chunk boundaries. This example does not add protocol framing, flow control or a universal cache-maintenance policy.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/18_uart_async_receive -d build/day5-18
```

Then flash using `west flash -d build/day5-18`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
