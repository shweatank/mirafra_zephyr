#define A DT_NODELABEL(room_sensor) /* Select a node by its DTS source label. */
#define B DT_ALIAS(ambient_temp) /* Select the application role using a normalized alias token. */
#define C DT_CHOSEN(zephyr_console) /* Select the node assigned to this system role. */
#define D DT_PATH(leds, led_0) /* Select the node by its normalized path components. */
