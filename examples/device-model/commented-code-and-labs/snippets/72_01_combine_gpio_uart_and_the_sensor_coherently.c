/* Application data model fragment. */
struct temperature_report { /* Define the fields used by this structure or instance. */
    int64_t timestamp_ms; /* Declare the local value, buffer or state used below. */
    int32_t micro_c; /* Declare the local value, buffer or state used below. */
    int error; /* Declare the local value, buffer or state used below. */
    bool valid; /* Declare the local value, buffer or state used below. */
}; /* Close the current scope or structure definition. */
K_MSGQ_DEFINE(reports, sizeof(struct temperature_report), 8, 8); /* Allocate a persistent bounded queue with copied items. */
