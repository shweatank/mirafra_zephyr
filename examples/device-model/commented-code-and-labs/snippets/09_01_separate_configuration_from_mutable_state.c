struct training_config { /* Define the fields used by this structure or instance. */
    struct i2c_dt_spec bus; /* Complete the current declaration or update the shown state. */
}; /* Close the current scope or structure definition. */

struct training_data { /* Define the fields used by this structure or instance. */
    struct k_mutex lock; /* Complete the current declaration or update the shown state. */
    int32_t temperature_micro_c; /* Declare the local value, buffer or state used below. */
    bool valid; /* Declare the local value, buffer or state used below. */
}; /* Close the current scope or structure definition. */
