/* Fragment showing the pattern; see pages 67–70 for real code. */
#define DT_DRV_COMPAT techdhaba_tmp102_training /* Normalize the compatible string for instance macros. */

#define TD_DEFINE(inst) /* Define this compile-time name or instance-generation macro. */ \
    static struct training_data td_data_##inst; /* Continue the multi-line driver instantiation macro. */ \
    static const struct training_config td_cfg_##inst = { /* Keep fixed configuration in persistent, read-only storage. */ \
        .bus = I2C_DT_SPEC_INST_GET(inst), /* Build the bus specification for this driver instance. */ \
    }; /* Close the current scope or structure definition. */ \
    DEVICE_DT_INST_DEFINE(inst, td_init, NULL, /* Register the object, init callback, state and API. */ \
        &td_data_##inst, &td_cfg_##inst, /* Continue the multi-line driver instantiation macro. */ \
        POST_KERNEL, CONFIG_SENSOR_INIT_PRIORITY, &td_api); /* Complete the current declaration or update the shown state. */

DT_INST_FOREACH_STATUS_OKAY(TD_DEFINE) /* Generate a device instance for each enabled matching node. */
