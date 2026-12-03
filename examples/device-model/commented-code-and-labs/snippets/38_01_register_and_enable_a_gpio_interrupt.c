static int setup_button_interrupt(void) /* Declare a private helper or callback function. */
{ /* Begin the function or control-flow body. */
    if (!gpio_is_ready_dt(&button)) return -ENODEV; /* Check the GPIO controller before using the pin. */
    int ret = gpio_pin_configure_dt(&button, GPIO_INPUT); /* Apply pin direction and combine Devicetree flags. */
    if (ret < 0) return ret; /* Handle the negative error before using the result. */
    gpio_init_callback(&button_cb, button_isr, BIT(button.pin)); /* Initialize the persistent callback and its pin mask. */
    ret = gpio_add_callback(button.port, &button_cb); /* Register the callback with its GPIO controller. */
    if (ret < 0) return ret; /* Handle the negative error before using the result. */
    ret = gpio_pin_interrupt_configure_dt( /* Select and enable the requested interrupt mode. */
        &button, GPIO_INT_EDGE_TO_ACTIVE); /* Complete the current declaration or update the shown state. */
    if (ret < 0) { /* Handle the negative error before using the result. */
        gpio_remove_callback(button.port, &button_cb); /* Remove the callback after setup fails or during teardown. */
    } /* Close the current scope or structure definition. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
