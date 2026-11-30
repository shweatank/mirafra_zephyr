/* Fragments: specifications and configured GPIOs are assumed. */
static int accepted; /* Complete the current declaration or update the shown state. */
static void debounce_work(struct k_work *work) /* Declare a private helper or callback function. */
{ /* Begin the function or control-flow body. */
    ARG_UNUSED(work); /* Explicitly mark callback arguments that are unused. */
    int value = gpio_pin_get_dt(&button); /* Read logical input state, accounting for polarity. */
    if (value < 0) { printk("read failed: %d\n", value); return; } /* Print the diagnostic or measurement in thread context. */
    if (value != accepted) { /* Check this condition before taking the following path. */
        accepted = value; /* Complete the current declaration or update the shown state. */
        if (value == 1) { /* Check this condition before taking the following path. */
            int rc = gpio_pin_toggle_dt(&led); /* Toggle the selected output and preserve its error status. */
            if (rc < 0) printk("toggle failed: %d\n", rc); /* Print the diagnostic or measurement in thread context. */
        } /* Close the current scope or structure definition. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */
K_WORK_DELAYABLE_DEFINE(debounce, debounce_work); /* Create persistent delayed work bound to its handler. */

static void edge_isr(const struct device *port, /* Declare a private helper or callback function. */
                     struct gpio_callback *cb, /* Complete the current declaration or update the shown state. */
                     gpio_port_pins_t pins) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    ARG_UNUSED(port); ARG_UNUSED(cb); /* Explicitly mark callback arguments that are unused. */
    if (pins & BIT(button.pin)) { /* Check this condition before taking the following path. */
        k_work_reschedule(&debounce, K_MSEC(30)); /* Restart the debounce interval without sleeping in the ISR. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */
