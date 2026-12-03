/* Fragment: recovery is a separate diagnostic decision. */
int recovery = i2c_recover_bus(target.bus); /* Attempt supported bus recovery and preserve its status. */
if (recovery < 0) { /* Check this condition before taking the following path. */
    /* Record unsupported or failed recovery; do not loop forever. */
} /* Close the current scope or structure definition. */
