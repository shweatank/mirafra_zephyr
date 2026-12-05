# Debug the STM32F407 example

Use a Zephyr v4.2.0 workspace, the supported Arm toolchain, STM32F407 Discovery,
ST-LINK probe and an installed OpenOCD runner. Set TD_REPO to the repository path.

```sh
west build -p always -b stm32f4_disco \
  "$TD_REPO/training/38-debugging/examples/minimal" -d build/td-debug-stm32
west flash -d build/td-debug-stm32
west debug -d build/td-debug-stm32 --runner openocd
```

At the GDB prompt:

```gdb
break policy_input
monitor reset halt
continue
info args
backtrace
next
info registers
```

Keep the ELF from this exact build. Break at policy_input before interpreting
the input value and the inclusive threshold comparison. Debug optimization can
still optimize individual variables, so use the source and register state when
a local is unavailable.

For an isolated native fatal experiment:

```sh
west build -p always -b native_sim/native/64 \
  "$TD_REPO/training/38-debugging/examples/practical" \
  -d build/td-fatal -- -DEXTRA_CONF_FILE=fatal.conf
build/td-fatal/zephyr/zephyr.exe -no-color -stop_at=2
```

That variant deliberately calls k_panic. Expect a fatal report and nonzero
termination. The default practical project keeps injection disabled. This
delivery executed the native fatal path, but did not attach a physical probe.
