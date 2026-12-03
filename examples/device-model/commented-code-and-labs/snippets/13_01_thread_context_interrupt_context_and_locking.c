K_SEM_DEFINE(service_needed, 0, 1); /* Create a persistent semaphore with initial count zero. */

/* Fragment inside an interrupt callback. */
k_sem_give(&service_needed); /* Signal a waiting thread without blocking this callback. */

/* Fragment inside a worker thread. */
for (;;) { /* Repeat the bounded work or application service loop. */
    k_sem_take(&service_needed, K_FOREVER); /* Wait for the event under the stated timeout policy. */
    /* Perform bounded processing or synchronous bus access. */
} /* Close the current scope or structure definition. */
