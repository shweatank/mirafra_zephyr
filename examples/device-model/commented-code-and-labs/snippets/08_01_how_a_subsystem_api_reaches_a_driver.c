struct demo_api { /* Define the fields used by this structure or instance. */
    int (*set)(const struct device *dev, unsigned int value); /* Declare the local value, buffer or state used below. */
}; /* Close the current scope or structure definition. */

static inline int demo_set(const struct device *dev, /* Declare a private helper or callback function. */
                           unsigned int value) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    const struct demo_api *api = dev->api; /* Select the instance’s driver operation table. */
    return api->set(dev, value); /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
