# Actual update extension - upstream integration lab
This starter confirms an image but does not include upload transport. Use the version-pinned Zephyr samples/subsys/mgmt/mcumgr/smp_svr as the transport baseline. Read its README and choose serial or BLE configuration for the actual target. Keep identical partition layout, signing key and upgrade strategy across images.
1. Build and factory-flash signed version A with MCUboot and a configured SMP server.
2. Build signed version B with an observable version string and the same key/layout.
3. Upload B using a compatible mcumgr client. Save image list and hash.
4. Mark B for TEST using the client's image-test operation and reset.
5. For rollback, omit confirmation in B, reset again, and inspect MCUboot logs for A.
6. Repeat with B calling boot_write_img_confirmed only after real health checks. Confirm it remains after reset.
7. Sign another image with an unrelated development key; verify rejection. Tamper with an image and verify rejection separately.
Transport flags and client command syntax depend on the selected client release. Record them rather than inventing universal commands.
Reference: https://docs.zephyrproject.org/4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.html
