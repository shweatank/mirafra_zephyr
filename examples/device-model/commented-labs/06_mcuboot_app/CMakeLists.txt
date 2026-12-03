# Require the CMake version supported by this training baseline.
cmake_minimum_required(VERSION 3.20.0)
# Load Zephyr before defining the application project.
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
# Name the application and enable the C compiler.
project(techdhaba_lab C)
# Compile the complete example implementation.
target_sources(app PRIVATE src/main.c)
