# SPDX-License-Identifier: Apache-2.0
cmake_minimum_required(VERSION 3.20.0)
get_filename_component(TD_UART_MODULE "${CMAKE_CURRENT_SOURCE_DIR}/module" ABSOLUTE)
list(APPEND ZEPHYR_EXTRA_MODULES ${TD_UART_MODULE})
# Reuse the exact USART2 ownership/pin setup of the interactive example.
set(DTC_OVERLAY_FILE "${TD_UART_MODULE}/samples/echo/boards/stm32f4_disco.overlay")
set(CONF_FILE "${TD_UART_MODULE}/samples/echo/prj.conf")
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_custom_uart_loopback)
target_sources(app PRIVATE src/main.c)
