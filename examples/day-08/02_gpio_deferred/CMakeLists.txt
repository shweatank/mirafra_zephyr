cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(td_day8_02_gpio_deferred)
target_sources(app PRIVATE src/main.c)
