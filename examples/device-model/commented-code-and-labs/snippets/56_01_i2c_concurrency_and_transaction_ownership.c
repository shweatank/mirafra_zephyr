/* Fragment inside a thread-context peripheral operation. */
k_mutex_lock(&data->lock, K_FOREVER); /* Acquire the per-instance lock before shared access. */
int ret = issue_command(cfg); /* Declare the local value, buffer or state used below. */
if (ret == 0) { /* Continue only when the previous operation succeeded. */
    ret = read_result(cfg, data); /* Pass these arguments to the operation shown here. */
} /* Close the current scope or structure definition. */
k_mutex_unlock(&data->lock); /* Release the lock on every operation exit path. */
return ret; /* Return the result to the caller without hiding errors. */
