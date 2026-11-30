#include <zephyr/kernel.h> /* Import zephyr/kernel.h declarations. */
#include <zephyr/device.h> /* Import zephyr/device.h declarations. */
#include <zephyr/drivers/sensor.h> /* Import zephyr/drivers/sensor.h declarations. */
#include <zephyr/sys/printk.h> /* Import zephyr/sys/printk.h declarations. */
#include <zephyr/sys/util.h> /* Import zephyr/sys/util.h declarations. */
#include <stdint.h> /* Import stdint.h declarations. */

#define TEMP_NODE DT_ALIAS(ambient_temp) /* Select the application role using a normalized alias token. */
BUILD_ASSERT(DT_NODE_HAS_STATUS(TEMP_NODE, okay), /* Reject an invalid hardware assumption at build time. */
             "Enable ambient-temp in the overlay"); /* Complete the current declaration or update the shown state. */
static const struct device *const sensor = DEVICE_DT_GET(TEMP_NODE); /* Obtain the linked device object selected by this node. */

int main(void) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    if (!device_is_ready(sensor)) { /* Check that device initialization succeeded. */
        printk("Sensor init failed; inspect bus and mode\n"); /* Print the diagnostic or measurement in thread context. */
        return 0; /* Return the result to the caller without hiding errors. */
    } /* Close the current scope or structure definition. */
    k_msleep(1000); /* Conservative teaching startup interval. */ /* Sleep in thread context and let other threads run. */
    for (;;) { /* Repeat the bounded work or application service loop. */
        struct sensor_value value; /* Complete the current declaration or update the shown state. */
        int ret = sensor_sample_fetch(sensor); /* Fetch a fresh sample into the driver’s private cache. */
        if (ret == 0) { /* Continue only when the previous operation succeeded. */
            ret = sensor_channel_get(sensor, /* Copy the requested cached channel into sensor_value. */
                SENSOR_CHAN_AMBIENT_TEMP, &value); /* Complete the current declaration or update the shown state. */
        } /* Close the current scope or structure definition. */
        if (ret < 0) { /* Handle the negative error before using the result. */
            printk("Temperature read failed: %d\n", ret); /* Print the diagnostic or measurement in thread context. */
        } else { /* Handle the alternative or successful path. */
            int64_t u = (int64_t)value.val1 * 1000000 + value.val2; /* Declare the local value, buffer or state used below. */
            const char *sign = u < 0 ? "-" : ""; /* Declare the local value, buffer or state used below. */
            uint64_t magnitude = u < 0 ? (uint64_t)(-u) : (uint64_t)u; /* Declare the local value, buffer or state used below. */
            printk("Temperature %s%u.%06u C\n", sign, /* Print the diagnostic or measurement in thread context. */
                (unsigned int)(magnitude / 1000000), /* Pass these arguments to the operation shown here. */
                (unsigned int)(magnitude % 1000000)); /* Pass these arguments to the operation shown here. */
        } /* Close the current scope or structure definition. */
        k_msleep(1000); /* Sleep in thread context and let other threads run. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */
