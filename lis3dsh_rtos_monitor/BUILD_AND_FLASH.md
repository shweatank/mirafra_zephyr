# Build and Flash Instructions

## Requirements

- Ubuntu Linux
- Zephyr workspace and Python virtual environment
- Zephyr SDK
- west
- CMake
- OpenOCD
- STM32F4 Discovery board

## Activate the Zephyr Environment

    source ~/zephyrproject/.venv/bin/activate

## Enter the Project Directory

    cd ~/zephyrproject/mirafra_zephyr/lis3dsh_rtos_monitor

## Build

    west build -b stm32f4_disco/stm32f407xx -p always .

## Flash

    west flash --runner openocd

## UART Connection

The application configures USART2 for 115200 baud in app.overlay.

Connect a USB-to-TTL adapter:

- Adapter RXD to STM32 PA2 (USART2 TX)
- Adapter TXD to STM32 PA3 (USART2 RX)
- Adapter GND to STM32 GND

Use a serial terminal configured for 115200 baud, 8 data bits, no parity and 1 stop bit (8-N-1).

Example using minicom:

    minicom -D /dev/ttyUSB0 -b 115200

The actual serial device name may differ on your computer.

## Debugging

Use the ST-LINK interface and your configured OpenOCD/GDB environment for debugging.
