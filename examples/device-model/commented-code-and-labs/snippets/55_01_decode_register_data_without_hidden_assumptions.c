/* TMP102 normal-mode teaching conversion, two bytes MSB first. */
uint16_t word = ((uint16_t)raw[0] << 8) | raw[1]; /* Combine the MSB and LSB without alignment assumptions. */
int32_t code = word >> 4; /* Extract the 12-bit normal-mode measurement field. */
if (code & 0x800) { /* Check this condition before taking the following path. */
    code -= 4096;          /* Explicit 12-bit sign extension. */ /* Sign-extend the 12-bit two’s-complement value. */
} /* Close the current scope or structure definition. */
int32_t micro_c = code * 62500; /* Convert 0.0625 degrees per count to microdegrees. */
