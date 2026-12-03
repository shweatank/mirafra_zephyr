/* Use a 7-bit address directly, without shifting. */
uint8_t pointer = 0x00; /* Declare the local value, buffer or state used below. */
uint8_t bytes[2]; /* Declare the local value, buffer or state used below. */
int ret = i2c_write_read_dt(&target, &pointer, 1, bytes, 2); /* Write the register pointer, then read in one transaction. */
