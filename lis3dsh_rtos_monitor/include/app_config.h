
#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#define APP_SAMPLE_PERIOD_MS             100
#define APP_QUEUE_DEPTH                  8

#define APP_SENSOR_STACK_SIZE            2048
#define APP_PROCESS_STACK_SIZE           2048
#define APP_UART_STACK_SIZE              2048

#define APP_SENSOR_PRIORITY              5
#define APP_PROCESS_PRIORITY             6
#define APP_UART_PRIORITY                7

/* 0 = Real LIS3DSH hardware, 1 = simulated sensor data */
#define APP_SIMULATION_MODE              0

#define APP_TILT_THRESHOLD               6000

/* Independent Watchdog configuration */
#define APP_WATCHDOG_TIMEOUT_MS          10000
#define APP_WATCHDOG_CHECK_PERIOD_MS     2000

/* Timed wait used by consumer threads for heartbeat reporting */
#define APP_THREAD_WAIT_TIMEOUT_MS       500

#endif
