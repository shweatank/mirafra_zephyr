# Zephyr Based Real-Time Motion Detection System

## Overview

A real-time motion monitoring application developed using Zephyr RTOS and an STM32F4 Discovery board. The system reads three-axis acceleration data from the LIS3DSH accelerometer over SPI, processes the samples using separate RTOS threads, detects motion, indicates the dominant axis through onboard LEDs, and transmits results over UART.

## Hardware

- STM32F4 Discovery board (STM32F407VGT6)
- LIS3DSH 3-axis accelerometer
- Onboard LEDs
- USART2 serial interface
- ST-LINK debugger/programmer

## Features

- LIS3DSH accelerometer communication using SPI
- Periodic three-axis sensor acquisition
- Separate sensor acquisition, processing and UART threads
- Inter-thread communication using Zephyr message queues
- Acceleration magnitude calculation using integer square root
- Dominant-axis classification
- Motion detection using sample-to-sample acceleration differences
- Four onboard LED status indicators
- UART data reporting
- Independent watchdog supervision using thread heartbeat counters
- Queue-drop and sensor-error statistics

## Software Architecture

The application contains three main threads:

1. Sensor acquisition thread
   - Reads X, Y and Z acceleration values.
   - Adds sequence number and timestamp.
   - Sends samples to the raw message queue.

2. Data processing thread
   - Receives raw samples.
   - Calculates acceleration magnitude.
   - Determines the dominant axis.
   - Calculates motion score and motion status.
   - Updates the onboard LED status.
   - Sends processed data to the processed message queue.

3. UART transmission thread
   - Receives processed samples.
   - Formats the measurement information.
   - Transmits the output through USART2.

The main application also supervises thread heartbeats and feeds the independent watchdog when all three thread heartbeat counters are progressing.

## Motion Detection

The motion score is calculated from the difference between consecutive acceleration samples:

    SCORE = |Xcurrent - Xprevious|
          + |Ycurrent - Yprevious|
          + |Zcurrent - Zprevious|

The application compares this score against APP_MOTION_THRESHOLD.

- SCORE >= 2000: MOTION=DETECTED
- SCORE < 2000: MOTION=STATIONARY

The first sample is used as the baseline and is not classified as detected motion.

## Acceleration Magnitude

The acceleration magnitude is calculated as:

    MAG = sqrt(X*X + Y*Y + Z*Z)

An integer square-root algorithm is used.

## Dominant Axis and LED Indication

The application compares the absolute X, Y and Z readings to determine the dominant axis. APP_TILT_THRESHOLD is configured as 6000.

| LED | Indication |
|---|---|
| Green | Stable |
| Orange | X-axis dominant |
| Red | Y-axis dominant |
| Blue | Z-axis dominant |

## Communication

- Sensor interface: SPI1
- SPI pins: PA5 (SCK), PA6 (MISO), PA7 (MOSI)
- Sensor chip select: PE3
- UART interface: USART2
- UART TX/RX: PA2 / PA3
- UART baud rate configured in app.overlay: 115200

The application uses a custom LIS3DSH access module built on Zephyr's SPI API.

## Project Structure

    lis3dsh_rtos_monitor/
    ├── dts/
    │   └── bindings/
    │       └── sensor/
    │           └── st,lis3dsh.yaml
    ├── include/
    │   ├── app_config.h
    │   └── lis3dsh.h
    ├── src/
    │   ├── main.c
    │   └── lis3dsh.c
    ├── app.overlay
    ├── CMakeLists.txt
    ├── prj.conf
    ├── BUILD_AND_FLASH.md
    ├── TESTING.md
    └── README.md

## Build and Flash

See [BUILD_AND_FLASH.md](BUILD_AND_FLASH.md).

## Testing

See [TESTING.md](TESTING.md).

## Technologies

- C
- Zephyr RTOS
- STM32F407
- SPI
- UART
- GPIO
- Message queues
- Mutex synchronization
- Hardware watchdog
- DeviceTree
- CMake and west
