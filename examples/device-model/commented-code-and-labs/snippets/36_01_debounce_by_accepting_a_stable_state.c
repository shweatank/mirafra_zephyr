/* Replace the polling state setup and loop from page 37. */
int stable = gpio_pin_get_dt(&button); /* Read logical input state, accounting for polarity. */
if (stable < 0) return 0; /* Handle the negative error before using the result. */
int candidate = stable; /* Declare the local value, buffer or state used below. */
int64_t changed_at = k_uptime_get(); /* Read elapsed boot time in milliseconds. */
for (;;) { /* Repeat the bounded work or application service loop. */
    int sample = gpio_pin_get_dt(&button); /* Read logical input state, accounting for polarity. */
    if (sample < 0) { /* Handle the negative error before using the result. */
        printk("button read: %d\n", sample); /* Print the diagnostic or measurement in thread context. */
        return 0; /* Return the result to the caller without hiding errors. */
    } /* Close the current scope or structure definition. */
    int64_t now = k_uptime_get(); /* Read elapsed boot time in milliseconds. */
    if (sample != candidate) { /* Check this condition before taking the following path. */
        candidate = sample; /* Complete the current declaration or update the shown state. */
        changed_at = now; /* Complete the current declaration or update the shown state. */
    } /* Close the current scope or structure definition. */
    if (candidate != stable && now - changed_at >= 30) { /* Check this condition before taking the following path. */
        stable = candidate; /* Complete the current declaration or update the shown state. */
        if (stable == 1) { /* Check this condition before taking the following path. */
            int rc = gpio_pin_toggle_dt(&led); /* Toggle the selected output and preserve its error status. */
            if (rc < 0) { printk("toggle: %d\n", rc); return 0; } /* Print the diagnostic or measurement in thread context. */
        } /* Close the current scope or structure definition. */
    } /* Close the current scope or structure definition. */
    k_msleep(5); /* Sleep in thread context and let other threads run. */
} /* Close the current scope or structure definition. */
