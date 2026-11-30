/* Fragment; enable CONFIG_UART_USE_RUNTIME_CONFIGURE=y. */
struct uart_config cfg = { /* Define the fields used by this structure or instance. */
    .baudrate = 115200, /* Bind the named field to this value or implementation. */
    .parity = UART_CFG_PARITY_NONE, /* Bind the named field to this value or implementation. */
    .stop_bits = UART_CFG_STOP_BITS_1, /* Bind the named field to this value or implementation. */
    .data_bits = UART_CFG_DATA_BITS_8, /* Bind the named field to this value or implementation. */
    .flow_ctrl = UART_CFG_FLOW_CTRL_NONE, /* Bind the named field to this value or implementation. */
}; /* Close the current scope or structure definition. */
int ret = uart_configure(uart, &cfg); /* Request runtime line settings and check support. */
if (ret < 0) { /* Handle the negative error before using the result. */
    /* Unsupported format or runtime configuration must be handled. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
