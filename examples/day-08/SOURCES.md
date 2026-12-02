# Technical baseline and source references

Code/API baseline: Zephyr v4.2.0, commit
`413b789deb391d3a37d06b463288a5fe765ee57e`. The source and Kconfig were inspected
directly while writing the examples. Per-slide sources are retained in the
PowerPoint speaker notes and in the full text notes.

- Device API: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h
- I2C: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h
- Emulator: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/emul.h
- PM: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h
- Ring buffers: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/data_structures/ring_buffers.rst
- Thread analyzer: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/debug/thread_analyzer/Kconfig
- Fatal errors: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/other/fatal.rst
- Coredumps: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/debugging/coredump.rst

The custom register protocol and frame format are synthetic training contracts.
They do not describe a named commercial sensor. Linux-to-Zephyr mappings are
teaching comparisons, not claims of API or operating-system equivalence.
