# Use a debugger session with the ELF from the exact build.
# Native: gdb build/day8-debug/zephyr/zephyr.exe
# Cortex-M: use the board's configured runner/server and cross GDB.
break main
break read_sample
break fault_site
# continue
# backtrace
# info threads
# info registers
