/* Fragment: write a register pointer followed by a value. */
uint8_t command[] = { 0x02, 0x7f }; /* Declare the local value, buffer or state used below. */
int ret = i2c_write_dt(&target, command, sizeof(command)); /* Send the command bytes to the configured target. */
if (ret < 0) return ret; /* Handle the negative error before using the result. */
