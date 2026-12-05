# SPDX-License-Identifier: Apache-2.0
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_topic_lab)
target_sources(app PRIVATE src/main.c)

add_library(td_policy STATIC src/td_policy.c)
target_include_directories(td_policy PUBLIC include)
target_include_directories(td_policy PRIVATE internal)
target_link_libraries(td_policy PRIVATE zephyr_interface)
target_link_libraries(app PRIVATE td_policy)

add_library(td_units INTERFACE)
target_include_directories(td_units INTERFACE helpers)
target_link_libraries(app PRIVATE td_units)
