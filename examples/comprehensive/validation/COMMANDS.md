# Executed native build and run pattern

Environment: ZEPHYR_BASE=the pinned checkout; ZEPHYR_TOOLCHAIN_VARIANT=host.

Per-project CMake arguments: -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON.

## 01_boot
```sh
cmake -S projects/01_boot -B build/native_01_boot -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_01_boot -j 2
build/native_01_boot/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 01_boot_console.txt.

## 03_threads
```sh
cmake -S projects/03_threads -B build/native_03_threads -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_03_threads -j 2
build/native_03_threads/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 03_threads_console.txt.

## 04_mutex
```sh
cmake -S projects/04_mutex -B build/native_04_mutex -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_04_mutex -j 2
build/native_04_mutex/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 04_mutex_console.txt.

## 05_msgq
```sh
cmake -S projects/05_msgq -B build/native_05_msgq -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_05_msgq -j 2
build/native_05_msgq/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 05_msgq_console.txt.

## 06_zbus
```sh
cmake -S projects/06_zbus -B build/native_06_zbus -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_06_zbus -j 2
build/native_06_zbus/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 06_zbus_console.txt.

## 07_workqueue
```sh
cmake -S projects/07_workqueue -B build/native_07_workqueue -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_07_workqueue -j 2
build/native_07_workqueue/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 07_workqueue_console.txt.

## 12_ztest
```sh
cmake -S projects/12_ztest -B build/native_12_ztest -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_12_ztest -j 2
build/native_12_ztest/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 12_ztest_console.txt.

## 14_edge_pipeline
```sh
cmake -S projects/14_edge_pipeline -B build/native_14_edge_pipeline -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_14_edge_pipeline -j 2
build/native_14_edge_pipeline/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 14_edge_pipeline_console.txt.

## 15_ai_review
```sh
cmake -S projects/15_ai_review -B build/native_15_ai_review -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_15_ai_review -j 2
build/native_15_ai_review/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 15_ai_review_console.txt.

## 17_events
```sh
cmake -S projects/17_events -B build/native_17_events -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_17_events -j 2
build/native_17_events/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 17_events_console.txt.

## 18_fifo
```sh
cmake -S projects/18_fifo -B build/native_18_fifo -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_18_fifo -j 2
build/native_18_fifo/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 18_fifo_console.txt.

## 19_ringbuf
```sh
cmake -S projects/19_ringbuf -B build/native_19_ringbuf -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_19_ringbuf -j 2
build/native_19_ringbuf/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 19_ringbuf_console.txt.

## 20_memory
```sh
cmake -S projects/20_memory -B build/native_20_memory -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_20_memory -j 2
build/native_20_memory/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 20_memory_console.txt.

## 21_dynamic_threads
```sh
cmake -S projects/21_dynamic_threads -B build/native_21_dynamic_threads -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_21_dynamic_threads -j 2
build/native_21_dynamic_threads/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 21_dynamic_threads_console.txt.

## 22_periodic
```sh
cmake -S projects/22_periodic -B build/native_22_periodic -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_22_periodic -j 2
build/native_22_periodic/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 22_periodic_console.txt.

## 23_condvar
```sh
cmake -S projects/23_condvar -B build/native_23_condvar -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_23_condvar -j 2
build/native_23_condvar/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 23_condvar_console.txt.

## 24_virtual_driver
```sh
cmake -S projects/24_virtual_driver -B build/native_24_virtual_driver -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_24_virtual_driver -j 2
build/native_24_virtual_driver/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 24_virtual_driver_console.txt.

## 30_sensor_capstone
```sh
cmake -S projects/30_sensor_capstone -B build/native_30_sensor_capstone -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_30_sensor_capstone -j 2
build/native_30_sensor_capstone/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 30_sensor_capstone_console.txt.

## 31_poll
```sh
cmake -S projects/31_poll -B build/native_31_poll -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_31_poll -j 2
build/native_31_poll/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 31_poll_console.txt.

## 32_spinlock
```sh
cmake -S projects/32_spinlock -B build/native_32_spinlock -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_32_spinlock -j 2
build/native_32_spinlock/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 32_spinlock_console.txt.

## 13_debug
```sh
cmake -S projects/13_debug -B build/native_13_debug -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_13_debug -j 2
build/native_13_debug/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/1. Expected output checked. Actual console: 13_debug_console.txt.

## 29_pipe
```sh
cmake -S projects/29_pipe -B build/native_29_pipe -GNinja -DBOARD=native_sim/native/64 -DBUILD_VERSION=v4.2.0 -DZEPHYR_MODULES= -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/native_29_pipe -j 2
build/native_29_pipe/zephyr/zephyr.exe -no-color -stop_at=6
```
Observed configure/build/exit = 0/0/0. Expected output checked. Actual console: 29_pipe_console.txt.
