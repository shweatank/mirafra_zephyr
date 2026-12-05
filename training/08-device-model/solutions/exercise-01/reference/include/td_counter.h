#pragma once
#include <zephyr/device.h>
#include <errno.h>
struct td_counter_api { int (*read)(const struct device *, int *); };
static inline int td_counter_read(const struct device *d, int *out)
{
    if (d == NULL || out == NULL) { return -EINVAL; }
    const struct td_counter_api *api = d->api;
    return api->read(d, out);
}
