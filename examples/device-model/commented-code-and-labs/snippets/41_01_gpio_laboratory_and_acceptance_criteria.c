int level = gpio_pin_get_dt(&button); /* Read logical input state, accounting for polarity. */
if (level < 0) { /* Handle the negative error before using the result. */
    printk("GPIO read failed: %d\n", level); /* Print the diagnostic or measurement in thread context. */
} /* Close the current scope or structure definition. */
/* Repeat with released, held and bouncing inputs. */
