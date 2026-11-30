static DEVICE_API(sensor, td_api) = { /* Place the shared operation table in the sensor API class. */
    .sample_fetch = td_fetch, /* Bind the named field to this value or implementation. */
    .channel_get = td_get, /* Bind the named field to this value or implementation. */
}; /* Close the current scope or structure definition. */

#define TD_DEFINE(inst) /* Define this compile-time name or instance-generation macro. */ \
    static struct td_data td_data_##inst; /* Continue the multi-line driver instantiation macro. */ \
    static const struct td_config td_cfg_##inst = { /* Keep fixed configuration in persistent, read-only storage. */ \
        .bus = I2C_DT_SPEC_INST_GET(inst), /* Build the bus specification for this driver instance. */ \
    }; /* Close the current scope or structure definition. */ \
    DEVICE_DT_INST_DEFINE(inst, td_init, NULL, /* Register the object, init callback, state and API. */ \
        &td_data_##inst, &td_cfg_##inst, /* Continue the multi-line driver instantiation macro. */ \
        POST_KERNEL, CONFIG_SENSOR_INIT_PRIORITY, &td_api); /* Complete the current declaration or update the shown state. */

DT_INST_FOREACH_STATUS_OKAY(TD_DEFINE) /* Generate a device instance for each enabled matching node. */
