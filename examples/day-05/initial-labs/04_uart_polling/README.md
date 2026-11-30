# Lab 4: UART polling echo

Copy uart.overlay.example to app.overlay and replace the placeholder controller
label. Add the exact board pinctrl settings. The .example file is intentionally
not auto-applied. Select a free UART and connect a compatible USB-UART adapter.

```sh
west build -p always -b YOUR_BOARD 04_uart_polling -d build/day5-uart-poll
west flash -d build/day5-uart-poll
```

Expected: bytes typed on the lab UART return as an echo. Console diagnostics can
appear on another port. Disable terminal local echo to avoid apparent duplicates.
Use 115200 8N1 only after verifying the actual UART configuration. Test slow input
first. This polling example does not promise lossless burst reception.
