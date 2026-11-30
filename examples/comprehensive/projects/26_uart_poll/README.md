# UART polling with console ownership warning

Class C: hardware-dependent application.
Target: nrf52840dk/nrf52840; reference Zephyr v4.2.0. Native simulation validation is separately recorded in validation/.

## Build/run
```sh
west build -p always -b nrf52840dk/nrf52840 projects/26_uart_poll -d build/26_uart_poll
west flash -d build/26_uart_poll
```
Read the commented source, CMakeLists.txt and prj.conf. No overlay is needed unless this folder supplies one or explicitly requests board adaptation.

## Expected behavior, not a captured result
A line is transmitted over the board console UART.

## Exercise and acceptance
Use a separate UART for an async/IRQ extension. Do not register competing callbacks on a console/shell-owned peripheral.

## Debugging
Check every return value and configuration warning. Use matching ELF/.config/DTS. The source defines thread/ISR context in comments; do not move blocking calls into callbacks without checking their execution context.
