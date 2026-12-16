# Testing and Validation

## Sensor Communication

The application reads the LIS3DSH WHO_AM_I register and checks for device ID 0x3F before configuring the sensor.

The sensor is configured through SPI register access.

## Sensor Sampling

The sensor acquisition thread reads X, Y and Z values every 100 ms and places samples into a Zephyr message queue.

Each sample contains:
- Sequence number
- System uptime timestamp
- X-axis value
- Y-axis value
- Z-axis value

## Processing Validation

The processing thread calculates:

- Acceleration magnitude using integer square root
- Dominant axis using absolute axis values
- Motion score using differences between consecutive samples
- Motion status using the configured threshold

The first sample establishes the baseline for motion comparison.

## LED Validation

Check the onboard LED indications:

- Green: stable
- Orange: X-axis dominant
- Red: Y-axis dominant
- Blue: Z-axis dominant

## UART Validation

The UART thread sends formatted sample information through USART2.

Example output format:

    SEQ=10 TIME=1000 X=100 Y=200 Z=16000 MAG=16001 DIR=Z_AXIS MOTION=STATIONARY SCORE=25

The values above illustrate the output format; actual sensor readings vary.

## Watchdog Validation

The main application periodically checks the heartbeat counters of:

- Sensor acquisition thread
- Data processing thread
- UART transmission thread

The watchdog is fed only when all three counters have progressed during the supervision interval. If a heartbeat does not progress, the application skips feeding the watchdog so that the configured watchdog reset can occur.

## Error and Queue Statistics

The application tracks:
- Sensor read errors
- Raw message queue drops
- Processed message queue drops

These statistics are reported through the Zephyr logging system.

## Configuration

Important application configuration values are in include/app_config.h.

- Sampling period: 100 ms
- Message queue depth: 8
- Thread stack sizes: 2048 bytes each
- Thread priorities: 5, 6 and 7
- Tilt threshold: 6000
- Watchdog timeout: 10000 ms
- Watchdog check period: 2000 ms

The motion detection threshold is APP_MOTION_THRESHOLD, defined in src/main.c, with a value of 2000 unless overridden at compile time.
