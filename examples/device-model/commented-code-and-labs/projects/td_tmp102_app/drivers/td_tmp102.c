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

static int td_fetch(const struct device *dev, /* Declare a private helper or callback function. */
                    enum sensor_channel chan) /* Complete the current declaration or update the shown state. */
{ /* Begin the function or control-flow body. */
    const struct td_config *cfg = dev->config; /* Access this instance’s immutable driver configuration. */
    struct td_data *data = dev->data; /* Access this instance’s private mutable state. */
    if (chan != SENSOR_CHAN_ALL && /* Check this condition before taking the following path. */
        chan != SENSOR_CHAN_AMBIENT_TEMP) { /* Complete the current declaration or update the shown state. */
        return -ENOTSUP; /* Reject an unsupported channel or operating mode. */
    } /* Close the current scope or structure definition. */
    k_mutex_lock(&data->lock, K_FOREVER); /* Acquire the per-instance lock before shared access. */
    data->valid = false; /* Invalidate the cache so stale data cannot appear fresh. */
    uint16_t word; /* Declare the local value, buffer or state used below. */
    int ret = td_read16(cfg, TD_REG_TEMP, &word); /* Declare the local value, buffer or state used below. */
    if (ret == 0) { /* Continue only when the previous operation succeeded. */
        int32_t code = word >> 4; /* Extract the 12-bit normal-mode measurement field. */
        if (code & 0x800) code -= 4096; /* Sign-extend the 12-bit two’s-complement value. */
        data->micro_c = code * 62500; /* Convert 0.0625 degrees per count to microdegrees. */
        data->valid = true; /* Publish a valid cache only after successful conversion. */
    } /* Close the current scope or structure definition. */
    k_mutex_unlock(&data->lock); /* Release the lock on every operation exit path. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */

static int td_get(const struct device *dev, /* Declare a private helper or callback function. */
                  enum sensor_channel chan, struct sensor_value *val) /* Complete the current declaration or update the shown state. */
{ /* Begin the function or control-flow body. */
    struct td_data *data = dev->data; /* Access this instance’s private mutable state. */
    if (chan != SENSOR_CHAN_AMBIENT_TEMP) return -ENOTSUP; /* Check this condition before taking the following path. */
    k_mutex_lock(&data->lock, K_FOREVER); /* Acquire the per-instance lock before shared access. */
    int ret = 0; /* Declare the local value, buffer or state used below. */
    if (!data->valid) { /* Reject a read when no successful sample is cached. */
        ret = -EAGAIN; /* Complete the current declaration or update the shown state. */
    } else { /* Handle the alternative or successful path. */
        val->val1 = data->micro_c / 1000000; /* Store the whole-degree component, truncating toward zero. */
        val->val2 = data->micro_c % 1000000; /* Store the signed fractional component in microdegrees. */
    } /* Close the current scope or structure definition. */
    k_mutex_unlock(&data->lock); /* Release the lock on every operation exit path. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */

static int td_init(const struct device *dev) /* Declare a private helper or callback function. */
{ /* Begin the function or control-flow body. */
    const struct td_config *cfg = dev->config; /* Access this instance’s immutable driver configuration. */
    struct td_data *data = dev->data; /* Access this instance’s private mutable state. */
    k_mutex_init(&data->lock); /* Initialize this instance’s mutex before use. */
    data->valid = false; /* Invalidate the cache so stale data cannot appear fresh. */
    if (!i2c_is_ready_dt(&cfg->bus)) return -ENODEV; /* Check controller readiness, not sensor acknowledgement. */
    uint16_t config; /* Declare the local value, buffer or state used below. */
    int ret = td_read16(cfg, TD_REG_CONFIG, &config); /* Declare the local value, buffer or state used below. */
    if (ret < 0) return ret; /* Handle the negative error before using the result. */
    if (config & (TD_CFG_EXTENDED | TD_CFG_SHUTDOWN)) { /* Check this condition before taking the following path. */
        return -ENOTSUP; /* Reject an unsupported channel or operating mode. */
    } /* Close the current scope or structure definition. */
    return 0; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */

static DEVICE_API(sensor, td_api) = { /* Place the shared operation table in the sensor API class. */
    .sample_fetch = td_fetch, /* Bind the named field to this value or implementation. */
    .channel_get = td_get, /* Bind the named field to this value or implementation. */
}; /* Close the current scope or structure definition. */

#define TD_DEFINE(inst) /* Define this compile-time name or instance-generation macro. */ \
    static struct td_data td_data_##inst; /* Continue the multi-line driver instantiation macro. */ \
    static const struct td_config td_cfg_##inst = { /* Keep fixed configuration in persistent, read-only storage. */ \
        .bus = I2C_DT_SPEC_INST_GET(inst), /* Build the bus specification for this driver instance. */ \
    }; /* Close the current scope or structure definition. */ \
    DEVICE_DT_INST_DEFINE(inst, td_init, NULL, /* Register the object, init callback, state and API. */ \
        &td_data_##inst, &td_cfg_##inst, /* Continue the multi-line driver instantiation macro. */ \
        POST_KERNEL, CONFIG_SENSOR_INIT_PRIORITY, &td_api); /* Complete the current declaration or update the shown state. */

DT_INST_FOREACH_STATUS_OKAY(TD_DEFINE) /* Generate a device instance for each enabled matching node. */
