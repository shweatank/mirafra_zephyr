static int td_fetch(const struct device *dev, /* Declare a private helper or callback function. */
                    enum sensor_channel chan) /* Complete the current declaration or update the shown state. */
{ /* Begin the function or control-flow body. */
    const struct td_config *cfg = dev->config; /* Access this instance’s immutable driver configuration. */
    struct td_data *data = dev->data; /* Access this instance’s private mutable state. */
    if (chan != SENSOR_CHAN_ALL && /* Check this condition before taking the following path. */
        chan != SENSOR_CHAN_AMBIENT_TEMP) { /* Complete the current declaration or update the shown state. */
        return -ENOTSUP; /* Reject an unsupported channel or operating mode. */
    } /* Close the current scope or structure definition. */
    k_mutex_lock(&data->lock, K_FOREVER); /* Acquire the per-instance lock before shared access. */
    data->valid = false; /* Invalidate the cache so stale data cannot appear fresh. */
    uint16_t word; /* Declare the local value, buffer or state used below. */
    int ret = td_read16(cfg, TD_REG_TEMP, &word); /* Declare the local value, buffer or state used below. */
    if (ret == 0) { /* Continue only when the previous operation succeeded. */
        int32_t code = word >> 4; /* Extract the 12-bit normal-mode measurement field. */
        if (code & 0x800) code -= 4096; /* Sign-extend the 12-bit two’s-complement value. */
        data->micro_c = code * 62500; /* Convert 0.0625 degrees per count to microdegrees. */
        data->valid = true; /* Publish a valid cache only after successful conversion. */
    } /* Close the current scope or structure definition. */
    k_mutex_unlock(&data->lock); /* Release the lock on every operation exit path. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
