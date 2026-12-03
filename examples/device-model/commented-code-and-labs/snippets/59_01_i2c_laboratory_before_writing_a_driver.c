uint8_t pointer = 0x01; /* Declare the local value, buffer or state used below. */
uint8_t config_bytes[2]; /* Declare the local value, buffer or state used below. */
int ret = i2c_write_read_dt(&target, &pointer, 1, config_bytes, 2); /* Write the register pointer, then read in one transaction. */
if (ret < 0) { /* Handle the negative error before using the result. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
