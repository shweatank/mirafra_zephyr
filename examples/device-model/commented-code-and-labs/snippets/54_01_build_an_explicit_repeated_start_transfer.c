/* Fragment equivalent to a common register read. */
uint8_t pointer = 0x00; /* Declare the local value, buffer or state used below. */
uint8_t raw[2]; /* Declare the local value, buffer or state used below. */
struct i2c_msg msgs[2] = { /* Define the fields used by this structure or instance. */
    { /* Begin the function or control-flow body. */
        .buf = &pointer, /* Bind the named field to this value or implementation. */
        .len = 1, /* Bind the named field to this value or implementation. */
        .flags = I2C_MSG_WRITE, /* Select transfer direction and transaction boundary flags. */
    }, /* Complete the current declaration or update the shown state. */
    { /* Begin the function or control-flow body. */
        .buf = raw, /* Bind the named field to this value or implementation. */
        .len = sizeof(raw), /* Use the actual object size to avoid a mismatched byte count. */
        .flags = I2C_MSG_READ | I2C_MSG_RESTART | I2C_MSG_STOP, /* Select transfer direction and transaction boundary flags. */
    }, /* Complete the current declaration or update the shown state. */
}; /* Close the current scope or structure definition. */
int ret = i2c_transfer_dt(&target, msgs, ARRAY_SIZE(msgs)); /* Execute the explicit message sequence on this target. */
if (ret < 0) return ret; /* Handle the negative error before using the result. */
