/* Fragment inside a driver initialization function. */
const struct training_config *cfg = dev->config; /* Access this instance’s immutable driver configuration. */

if (!i2c_is_ready_dt(&cfg->bus)) { /* Check controller readiness, not sensor acknowledgement. */
    return -ENODEV; /* Report that a required device is unavailable. */
} /* Close the current scope or structure definition. */
/* Initialize runtime state, then access the target if needed. */
