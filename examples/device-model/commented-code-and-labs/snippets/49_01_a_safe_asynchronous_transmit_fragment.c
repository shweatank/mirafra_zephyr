K_SEM_DEFINE(tx_finished, 0, 1); /* Create a persistent semaphore with initial count zero. */
static int tx_result; /* Complete the current declaration or update the shown state. */
static const uint8_t message[] = "TechDhaba\r\n"; /* Keep fixed configuration in persistent, read-only storage. */

static void async_cb(const struct device *dev, /* Declare a private helper or callback function. */
                     struct uart_event *evt, void *user) /* Complete the current declaration or update the shown state. */
{ /* Begin the function or control-flow body. */
    ARG_UNUSED(dev); ARG_UNUSED(user); /* Explicitly mark callback arguments that are unused. */
    if (evt->type == UART_TX_DONE) { /* Check this condition before taking the following path. */
        tx_result = 0; /* Complete the current declaration or update the shown state. */
        k_sem_give(&tx_finished); /* Signal a waiting thread without blocking this callback. */
    } else if (evt->type == UART_TX_ABORTED) { /* Check this condition before taking the following path. */
        tx_result = -EIO; /* Complete the current declaration or update the shown state. */
        k_sem_give(&tx_finished); /* Signal a waiting thread without blocking this callback. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */

/* One owner thread, after readiness and callback registration. */
int ret = uart_tx(uart, message, sizeof(message) - 1, 1000000); /* Submit an asynchronous transfer with a persistent buffer. */
if (ret < 0) return ret; /* Handle the negative error before using the result. */
k_sem_take(&tx_finished, K_FOREVER); /* Wait for the event under the stated timeout policy. */
return tx_result; /* Return the result to the caller without hiding errors. */
