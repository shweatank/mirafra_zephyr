if (!gpio_is_ready_dt(&led) || !gpio_is_ready_dt(&button)) { /* Check the GPIO controller before using the pin. */
    return -ENODEV; /* Report that a required device is unavailable. */
} /* Close the current scope or structure definition. */
