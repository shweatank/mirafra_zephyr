/* Callback fragment: inspect only the valid RX region. */
if (evt->type == UART_RX_RDY) { /* Check this condition before taking the following path. */
    const uint8_t *p = evt->data.rx.buf + evt->data.rx.offset; /* Complete the current declaration or update the shown state. */
    size_t count = evt->data.rx.len; /* Declare the local value, buffer or state used below. */
    /* Copy count bytes from p into an owned bounded queue. */
    /* Keep the driver buffer untouched until release. */
} /* Close the current scope or structure definition. */
