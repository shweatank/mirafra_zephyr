#define DT_DRV_COMPAT techdhaba_tmp102_training /* Normalize the compatible string for instance macros. */
#include <zephyr/device.h> /* Import zephyr/device.h declarations. */
#include <zephyr/drivers/i2c.h> /* Import zephyr/drivers/i2c.h declarations. */
#include <zephyr/drivers/sensor.h> /* Import zephyr/drivers/sensor.h declarations. */
#include <zephyr/kernel.h> /* Import zephyr/kernel.h declarations. */
#include <zephyr/sys/byteorder.h> /* Import zephyr/sys/byteorder.h declarations. */
#include <zephyr/sys/util.h> /* Import zephyr/sys/util.h declarations. */
#include <errno.h> /* Import errno.h declarations. */
#include <stdbool.h> /* Import stdbool.h declarations. */
#include <stdint.h> /* Import stdint.h declarations. */

#define TD_REG_TEMP 0x00 /* Define this compile-time name or instance-generation macro. */
#define TD_REG_CONFIG 0x01 /* Define this compile-time name or instance-generation macro. */
#define TD_CFG_EXTENDED BIT(4) /* Define this compile-time name or instance-generation macro. */
#define TD_CFG_SHUTDOWN BIT(8) /* Define this compile-time name or instance-generation macro. */

struct td_config { /* Define the fields used by this structure or instance. */
    struct i2c_dt_spec bus; /* Complete the current declaration or update the shown state. */
}; /* Close the current scope or structure definition. */
struct td_data { /* Define the fields used by this structure or instance. */
    struct k_mutex lock; /* Complete the current declaration or update the shown state. */
    int32_t micro_c; /* Declare the local value, buffer or state used below. */
    bool valid; /* Declare the local value, buffer or state used below. */
}; /* Close the current scope or structure definition. */

static int td_read16(const struct td_config *cfg, /* Declare a private helper or callback function. */
                     uint8_t reg, uint16_t *value) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    uint8_t bytes[2]; /* Declare the local value, buffer or state used below. */
    int ret = i2c_write_read_dt(&cfg->bus, &reg, sizeof(reg), /* Write the register pointer, then read in one transaction. */
                               bytes, sizeof(bytes)); /* Use the actual object size to avoid a mismatched byte count. */
    if (ret < 0) return ret; /* Handle the negative error before using the result. */
    *value = sys_get_be16(bytes);
    return 0; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
