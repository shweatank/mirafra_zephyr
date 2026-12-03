#include <zephyr/device.h> /* Import zephyr/device.h declarations. */
#include <zephyr/drivers/i2c.h> /* Import zephyr/drivers/i2c.h declarations. */
#include <errno.h> /* Import errno.h declarations. */

#define TARGET_NODE DT_ALIAS(ambient_temp) /* Select the application role using a normalized alias token. */
static const struct i2c_dt_spec target = /* Keep fixed configuration in persistent, read-only storage. */
    I2C_DT_SPEC_GET(TARGET_NODE); /* Extract the I2C bus pointer and target address. */

static int check_bus(void) /* Declare a private helper or callback function. */
{ /* Begin the function or control-flow body. */
    return i2c_is_ready_dt(&target) ? 0 : -ENODEV; /* Check controller readiness, not sensor acknowledgement. */
} /* Close the current scope or structure definition. */
