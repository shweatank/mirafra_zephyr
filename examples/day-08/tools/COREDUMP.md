# Optional supported-target coredump exercise

Use application 09 on a target with Zephyr 4.2 coredump architecture support.
The native baseline does not claim to provide that backend.

1. Build the default app and attach its matching debugger first.
2. Add `fatal.conf;coredump.conf` with EXTRA_CONF_FILE on the supported target.
3. Capture the entire serial log, including coredump BEGIN/END markers.
4. Decode with `coredump_serial_log_parser.py capture.log dump.bin`.
5. Start `coredump_gdbserver.py EXACT_BUILD/zephyr/zephyr.elf dump.bin`.
6. Connect the matching architecture GDB to localhost:1234 and inspect the stack.

Scripts live under `zephyr/scripts/coredump/`. Run them with the workspace Python
and dependencies. An offline dump supplies captured state; it does not resume
the target. Missing memory and optimization can limit the reconstructed frames.

A deliberate `k_panic()` is the sample's fatal event. It is not an MPU fault or
a demonstration of physical Cortex-M fault registers. Use the Day 7 userspace
lab separately for memory-protection violations.
