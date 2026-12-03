/* Fragment: read two bytes from an 8-bit register address. */
uint8_t reg = 0x00; /* Declare the local value, buffer or state used below. */
uint8_t bytes[2]; /* Declare the local value, buffer or state used below. */
int ret = i2c_write_read_dt(&target, &reg, sizeof(reg), /* Write the register pointer, then read in one transaction. */
                           bytes, sizeof(bytes)); /* Use the actual object size to avoid a mismatched byte count. */
if (ret < 0) return ret; /* Handle the negative error before using the result. */
