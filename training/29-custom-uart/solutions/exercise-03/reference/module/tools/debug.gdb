# Run after west debug -d build/td-uart, or source from the matching Arm GDB.
# The debug server/probe must already be connected before using memory reads.
break td_uart_init
break td_uart_isr
break custom_write
break custom_read
# When halted after initialization:
# p td_app_error
# x/6wx 0x40004400
# WARNING: x/6wx reads DR as well and consumes a pending RX byte!
# Prefer individual non-DR registers for live RX investigation:
# x/wx 0x40004400   # SR (reading SR participates in error-clear sequences)
# x/wx 0x40004408   # BRR
# x/wx 0x4000440c   # CR1
# Do not use a debugger's auto-refresh register window on DR.
