# SPDX-License-Identifier: Apache-2.0
zephyr_include_directories(include)
zephyr_library()
zephyr_library_sources_ifdef(CONFIG_TD_UART_STM32F407
  drivers/td_uart_stm32f407.c
  drivers/td_uart_hw.c)
zephyr_library_include_directories(drivers)
