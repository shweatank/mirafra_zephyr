/* Conceptual control flow; use only with a documented PM contract. */
ret = pm_device_runtime_get(dev); /* Acquire a runtime PM usage reference before access. */
if (ret < 0) { /* Handle the negative error before using the result. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
ret = perform_documented_operation(dev); /* Pass these arguments to the operation shown here. */
int pm_ret = pm_device_runtime_put(dev); /* Release the runtime PM reference after the operation. */
return ret < 0 ? ret : pm_ret; /* Return the result to the caller without hiding errors. */
