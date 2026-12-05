# SPDX-License-Identifier: Apache-2.0
zephyr_library()
zephyr_library_sources_ifdef(CONFIG_TD_GPIO_STM32F407
  drivers/gpio_td_stm32f407.c drivers/td_gpio_hw.c)
zephyr_library_include_directories(drivers)
