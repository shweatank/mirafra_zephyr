#include <errno.h> // Declare ENODEV for a controller-readiness failure.
#include <zephyr/kernel.h> // Declare the thread delay used between readings.
#include <zephyr/drivers/i2c.h> // Declare Devicetree I2C specifications and register-read helpers.
#include <zephyr/sys/byteorder.h> // Declare conversion from two big-endian register bytes.
#include <zephyr/sys/printk.h> // Declare diagnostic output without floating-point formatting.

static const struct i2c_dt_spec sensor = I2C_DT_SPEC_GET(DT_NODELABEL(tmp117)); // Resolve controller and seven-bit target address from the overlay.

int main(void) // Execute sensor transfers in a thread that may block.
{ // Begin sensor readiness checks and acquisition.
    if (!i2c_is_ready_dt(&sensor)) { // Check controller initialization, not the physical presence of the sensor.
        printk("I2C controller unavailable\n"); // Report the failed controller readiness check.
        return -ENODEV; // End the thread before attempting a transfer on an unavailable bus.
    } // Finish the controller-readiness guard.
    for (;;) { // Retry acquisition periodically until reset.
        uint8_t bytes[2]; // Allocate the two-byte temperature register response.
        int rc = i2c_burst_read_dt(&sensor, 0x00, bytes, sizeof(bytes)); // Read register 0x00 using this device's register protocol.
        if (rc == 0) { // Interpret the bytes only after a successful transfer.
            int16_t raw = (int16_t)sys_get_be16(bytes); // Decode the big-endian two's-complement temperature value.
            int32_t milli_c = (int32_t)raw * 1000 / 128; // Convert 1/128-degree units to truncated integer millidegrees.
            printk("temperature_mC=%d\n", milli_c); // Print the signed temperature without requiring float printf support.
        } else { // Handle an unacknowledged, timed-out or otherwise failed transaction.
            printk("I2C read failed: %d\n", rc); // Preserve the driver error and avoid publishing invalid data.
        } // Finish handling one register-read result.
        k_msleep(1000); // Release the CPU before the next acquisition attempt.
    } // Repeat the sensor-read cycle.
    return 0; // Supply a normal return if the endless loop is later changed.
} // Finish the sensor application's main thread.
