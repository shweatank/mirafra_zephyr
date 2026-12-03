/* Algorithm fragment; queue ownership and locking are omitted. */
if (uart_irq_tx_ready(dev)) { /* Check whether the TX FIFO can accept data. */
    size_t available = tx_queue_contiguous_bytes(); /* Declare the local value, buffer or state used below. */
    if (available == 0) { /* Check this condition before taking the following path. */
        uart_irq_tx_disable(dev); /* Disable TX interrupts when no queued data remains. */
    } else { /* Handle the alternative or successful path. */
        int sent = uart_fifo_fill(dev, tx_queue_pointer(), available); /* Write only what fits and use the accepted byte count. */
        if (sent > 0) tx_queue_consume((size_t)sent); /* Check this condition before taking the following path. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */
