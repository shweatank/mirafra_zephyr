#include <sensor.h>
#include <sensor_internal.h>
#include <training_config.h>
int sensor_read_c(void) { return 25 + SENSOR_INTERNAL_OFFSET; }
