# Require a sufficiently recent CMake version.
cmake_minimum_required(VERSION 3.28.0)
# Load the Zephyr build environment.
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
# Name this standalone application project.
project(gpio_training)
# Add the indicated source file to the application build.
target_sources(app PRIVATE src/main.c)
