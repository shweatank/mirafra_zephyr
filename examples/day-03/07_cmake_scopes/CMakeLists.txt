cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_cmake_scopes)

# No .c files are compiled for this target; it carries usage requirements.
add_library(training_config INTERFACE)
target_include_directories(training_config INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/config/include)
target_compile_definitions(training_config INTERFACE TD_TRAINING_BUILD=1)

# Compile implementation files once, within this library.
add_library(td_sensor STATIC sensor/src/sensor.c)
# Zephyr's build requirements reach this library; do not re-export them here.
target_link_libraries(td_sensor PRIVATE zephyr_interface)
target_include_directories(td_sensor
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/sensor/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/sensor/internal)
# Both td_sensor and app need training_config's usage requirements.
target_link_libraries(td_sensor PUBLIC training_config)

target_sources(app PRIVATE src/main.c)
# app consumes td_sensor's public requirements even though this link is PRIVATE.
target_link_libraries(app PRIVATE td_sensor)
