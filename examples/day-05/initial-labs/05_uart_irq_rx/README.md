# Lab 5: Interrupt-driven receive with thread echo

Use a real uartlab overlay as in Lab 4. The driver must implement the UART
interrupt API. Use a dedicated UART. Do not enable the async callback API on the
same peripheral. The callback drains RX and copies bytes into a 128-byte queue.
The main thread transmits the echo with polling. Drops appear on idle timeouts.

```sh
west build -p always -b YOUR_BOARD 05_uart_irq_rx -d build/day5-uart-irq
west flash -d build/day5-uart-irq
```

Compare individual characters with pasted bursts. Explain why a bounded queue and
slow output can still lose bytes. Extension: add line framing, a drop recovery
policy, and UART error handling supported by the chosen controller. This small
lab does not claim complete protocol error recovery or interrupt-driven TX.
