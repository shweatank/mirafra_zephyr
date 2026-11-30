# Require a sufficiently recent CMake version.
cmake_minimum_required(VERSION 3.28.0)
# Expose this application’s local DTS bindings.
set(DTS_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
# Load the Zephyr build environment.
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
# Name this standalone application project.
project(td_tmp102_app)
# Add the indicated source file to the application build.
target_sources(app PRIVATE src/main.c)
# Add driver source only when its Kconfig option is enabled.
target_sources_ifdef(CONFIG_TD_TMP102 app PRIVATE
# Add the indicated source file to the application build.
                    drivers/td_tmp102.c)
