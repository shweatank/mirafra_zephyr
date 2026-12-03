const struct device *sensor = DEVICE_DT_GET(DT_ALIAS(ambient_temp)); /* Obtain the linked device object selected by this node. */
if (!device_is_ready(sensor)) { /* Check that device initialization succeeded. */
    return -ENODEV; /* Report that a required device is unavailable. */
} /* Close the current scope or structure definition. */
int ret = sensor_sample_fetch(sensor); /* Fetch a fresh sample into the driver’s private cache. */
