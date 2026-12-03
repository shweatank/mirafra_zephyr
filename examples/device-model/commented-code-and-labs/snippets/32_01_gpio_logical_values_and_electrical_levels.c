int state = gpio_pin_get_dt(&button); /* Read logical input state, accounting for polarity. */
if (state < 0) { /* Check this condition before taking the following path. */
    return state; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
if (state == 1) { /* Check this condition before taking the following path. */
    /* Button is logically active. */
} /* Close the current scope or structure definition. */
