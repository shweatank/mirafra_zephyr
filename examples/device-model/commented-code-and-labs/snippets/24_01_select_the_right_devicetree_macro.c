#include <zephyr/devicetree.h> /* Import zephyr/devicetree.h declarations. */
#include <zephyr/sys/util.h> /* Import zephyr/sys/util.h declarations. */

#define TEMP_NODE DT_ALIAS(ambient_temp) /* Select the application role using a normalized alias token. */
BUILD_ASSERT(DT_NODE_HAS_STATUS(TEMP_NODE, okay), /* Reject an invalid hardware assumption at build time. */
             "Enable the ambient-temp sensor alias"); /* Complete the current declaration or update the shown state. */
