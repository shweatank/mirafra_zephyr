/* Callback structure; the complete RX implementation is on page 48. */
if (!uart_irq_update(dev)) { /* Refresh UART IRQ status before testing event conditions. */
    return; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
if (uart_irq_rx_ready(dev)) { /* Check whether the receive FIFO needs servicing. */
    /* Read until uart_fifo_read() returns fewer bytes than requested. */
} /* Close the current scope or structure definition. */
