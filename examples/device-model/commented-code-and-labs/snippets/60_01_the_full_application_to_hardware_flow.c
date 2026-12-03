/* Application enters the sensor subsystem. */
int ret = sensor_sample_fetch(sensor); /* Fetch a fresh sample into the driver’s private cache. */
/* The sensor driver calls the I2C controller API. */
/* The controller generates START, address, data and STOP. */
