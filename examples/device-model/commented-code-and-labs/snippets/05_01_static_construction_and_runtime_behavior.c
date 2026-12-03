#include <zephyr/device.h> /* Import zephyr/device.h declarations. */
#include <zephyr/devicetree.h> /* Import zephyr/devicetree.h declarations. */

#define CONSOLE_NODE DT_CHOSEN(zephyr_console) /* Select the node assigned to this system role. */
static const struct device *const console = /* Keep fixed configuration in persistent, read-only storage. */
    DEVICE_DT_GET(CONSOLE_NODE); /* Obtain the linked device object selected by this node. */
