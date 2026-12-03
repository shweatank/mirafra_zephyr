static struct gpio_callback button_cb; /* Complete the current declaration or update the shown state. */
K_SEM_DEFINE(button_event, 0, 1); /* Create a persistent semaphore with initial count zero. */

static void button_isr(const struct device *port, /* Declare a private helper or callback function. */
                       struct gpio_callback *cb, /* Complete the current declaration or update the shown state. */
                       gpio_port_pins_t pins) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    ARG_UNUSED(port); /* Explicitly mark callback arguments that are unused. */
    ARG_UNUSED(cb); /* Explicitly mark callback arguments that are unused. */
    if (pins & BIT(button.pin)) { /* Check this condition before taking the following path. */
        k_sem_give(&button_event); /* Signal a waiting thread without blocking this callback. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */
