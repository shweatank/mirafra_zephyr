int ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE); /* Apply pin direction and combine Devicetree flags. */
if (ret < 0) { /* Handle the negative error before using the result. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
ret = gpio_pin_configure_dt(&button, GPIO_INPUT); /* Apply pin direction and combine Devicetree flags. */
if (ret < 0) { /* Handle the negative error before using the result. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
