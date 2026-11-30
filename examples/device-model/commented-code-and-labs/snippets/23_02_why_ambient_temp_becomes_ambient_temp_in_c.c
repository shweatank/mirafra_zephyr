#define TEMP_NODE DT_ALIAS(ambient_temp) /* Select the application role using a normalized alias token. */
/* Correct: an identifier token, not a quoted string. */
const struct device *temp = DEVICE_DT_GET(TEMP_NODE); /* Obtain the linked device object selected by this node. */
