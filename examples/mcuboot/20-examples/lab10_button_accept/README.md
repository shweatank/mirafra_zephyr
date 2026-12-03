# 10 — Button approval with a deadline

Requires sw0 alias and suitable board pull configuration. For clarity this accepts a held button and has no debounce; a product should require a debounced new press after startup. Hardware readiness/setup failures return without confirming; a user reset or independently configured watchdog is needed to revert in those paths.
