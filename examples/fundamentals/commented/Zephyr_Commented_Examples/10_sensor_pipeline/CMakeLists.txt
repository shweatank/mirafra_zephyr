cmake_minimum_required(VERSION 3.28.0) # Require the selected course baseline of CMake.
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE}) # Load Zephyr from the intended source workspace.
project(example_10_sensor_pipeline) # Give this independent application a distinct project name.
target_sources(app PRIVATE src/main.c) # Add this application's C source to the firmware image.
