/* Fragment: mask and values use controller-local bit positions. */
gpio_port_pins_t mask = BIT(2) | BIT(3); /* Declare the local value, buffer or state used below. */
gpio_port_value_t values = BIT(2); /* Declare the local value, buffer or state used below. */
int ret = gpio_port_set_masked_raw(port, mask, values); /* Declare the local value, buffer or state used below. */
