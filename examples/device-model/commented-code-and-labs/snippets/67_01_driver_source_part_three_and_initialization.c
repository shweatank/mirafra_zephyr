static int td_get(const struct device *dev, /* Declare a private helper or callback function. */
                  enum sensor_channel chan, struct sensor_value *val) /* Complete the current declaration or update the shown state. */
{ /* Begin the function or control-flow body. */
    struct td_data *data = dev->data; /* Access this instance’s private mutable state. */
    if (chan != SENSOR_CHAN_AMBIENT_TEMP) return -ENOTSUP; /* Check this condition before taking the following path. */
    k_mutex_lock(&data->lock, K_FOREVER); /* Acquire the per-instance lock before shared access. */
    int ret = 0; /* Declare the local value, buffer or state used below. */
    if (!data->valid) { /* Reject a read when no successful sample is cached. */
        ret = -EAGAIN; /* Complete the current declaration or update the shown state. */
    } else { /* Handle the alternative or successful path. */
        val->val1 = data->micro_c / 1000000; /* Store the whole-degree component, truncating toward zero. */
        val->val2 = data->micro_c % 1000000; /* Store the signed fractional component in microdegrees. */
    } /* Close the current scope or structure definition. */
    k_mutex_unlock(&data->lock); /* Release the lock on every operation exit path. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */

static int td_init(const struct device *dev) /* Declare a private helper or callback function. */
{ /* Begin the function or control-flow body. */
    const struct td_config *cfg = dev->config; /* Access this instance’s immutable driver configuration. */
    struct td_data *data = dev->data; /* Access this instance’s private mutable state. */
    k_mutex_init(&data->lock); /* Initialize this instance’s mutex before use. */
    data->valid = false; /* Invalidate the cache so stale data cannot appear fresh. */
    if (!i2c_is_ready_dt(&cfg->bus)) return -ENODEV; /* Check controller readiness, not sensor acknowledgement. */
    uint16_t config; /* Declare the local value, buffer or state used below. */
    int ret = td_read16(cfg, TD_REG_CONFIG, &config); /* Declare the local value, buffer or state used below. */
    if (ret < 0) return ret; /* Handle the negative error before using the result. */
    if (config & (TD_CFG_EXTENDED | TD_CFG_SHUTDOWN)) { /* Check this condition before taking the following path. */
        return -ENOTSUP; /* Reject an unsupported channel or operating mode. */
    } /* Close the current scope or structure definition. */
    return 0; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
