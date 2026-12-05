# SPDX-License-Identifier: Apache-2.0
cmake_minimum_required(VERSION 3.20.0)
get_filename_component(TD_GPIO_MODULE "${CMAKE_CURRENT_SOURCE_DIR}/module" ABSOLUTE)
list(APPEND ZEPHYR_EXTRA_MODULES ${TD_GPIO_MODULE})
set(DTC_OVERLAY_FILE "${TD_GPIO_MODULE}/samples/blink/boards/stm32f4_disco.overlay")
set(CONF_FILE "${TD_GPIO_MODULE}/samples/blink/prj.conf")
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_custom_gpio_button)
target_sources(app PRIVATE src/main.c)
