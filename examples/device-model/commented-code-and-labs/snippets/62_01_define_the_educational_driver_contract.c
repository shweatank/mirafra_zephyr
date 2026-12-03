if (chan != SENSOR_CHAN_ALL && chan != SENSOR_CHAN_AMBIENT_TEMP) { /* Check this condition before taking the following path. */
    return -ENOTSUP; /* Reject an unsupported channel or operating mode. */
} /* Close the current scope or structure definition. */
data->valid = false; /* Invalidate the cache so stale data cannot appear fresh. */
/* Set valid only after the transfer and conversion succeed. */
