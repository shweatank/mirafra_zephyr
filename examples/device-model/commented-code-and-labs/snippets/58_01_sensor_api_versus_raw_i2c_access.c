#include <zephyr/drivers/sensor.h> /* Import zephyr/drivers/sensor.h declarations. */

/* Fragment after selecting and checking a sensor device. */
struct sensor_value temperature; /* Complete the current declaration or update the shown state. */
int ret = sensor_sample_fetch(sensor); /* Fetch a fresh sample into the driver’s private cache. */
if (ret == 0) { /* Continue only when the previous operation succeeded. */
    ret = sensor_channel_get(sensor, SENSOR_CHAN_AMBIENT_TEMP, /* Copy the requested cached channel into sensor_value. */
                             &temperature); /* Complete the current declaration or update the shown state. */
} /* Close the current scope or structure definition. */
if (ret < 0) { /* Handle the negative error before using the result. */
    /* Do not publish temperature as a newly acquired sample. */
} /* Close the current scope or structure definition. */
