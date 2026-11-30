/* Conceptual sketch only: not a replacement for device.h. */
struct conceptual_device { /* Define the fields used by this structure or instance. */
    const char *name; /* Declare the local value, buffer or state used below. */
    const void *config; /* Complete the current declaration or update the shown state. */
    const void *api; /* Complete the current declaration or update the shown state. */
    void *data; /* Complete the current declaration or update the shown state. */
}; /* Close the current scope or structure definition. */
