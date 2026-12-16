cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(project)

target_include_directories(app PRIVATE include)

target_sources(app PRIVATE

    src/main.c

    drivers/gpio/gpio.c
    drivers/uart/uart.c
    drivers/wifi/wifi.c
    drivers/rfid/rfid.c
)
