/* SPDX-License-Identifier: Apache-2.0 */
#include <errno.h>
#include <zephyr/drivers/spi.h>
#include <zephyr/kernel.h>
static const struct spi_dt_spec spi =
    SPI_DT_SPEC_GET(DT_NODELABEL(spi_demo), SPI_OP_MODE_MASTER | SPI_WORD_SET(8), 0);
static uint8_t tx[2] = {0x80, 0x00}, rx[2];
static struct spi_buf tb = {.buf = tx, .len = sizeof(tx)}, rb = {.buf = rx, .len = sizeof(rx)};
static const struct spi_buf_set ts = {.buffers = &tb, .count = 1},
                                rs = {.buffers = &rb, .count = 1};

#include <zephyr/sys/atomic.h>
K_SEM_DEFINE(done, 0, 1);
static atomic_t transfer_rc;
static void completed(const struct device *dev, int rc, void *user)
{
    ARG_UNUSED(dev);
    ARG_UNUSED(user);
    atomic_set(&transfer_rc, rc);
    k_sem_give(&done);
}
int main(void)
{
    if (!spi_is_ready_dt(&spi)) {
        printk("SPI not ready\n");
        return 0;
    }
    const struct spi_driver_api *api = DEVICE_API_GET(spi, spi.bus);
    if (!api->transceive_async) {
        printk("SPI driver has no async implementation\n");
        return 0;
    }
    /* Zephyr 4.2 exposes spi_transceive_cb, not spi_transceive_cb_dt. */
    int rc = spi_transceive_cb(spi.bus, &spi.config, &ts, &rs, completed, NULL);
    if (rc) {
        printk("submission failed %d\n", rc);
        return 0;
    }
    if (k_sem_take(&done, K_MSEC(100))) {
        printk("deadline missed; keep all buffers alive\n");
        k_sem_take(&done, K_FOREVER);
    }
    rc = (int)atomic_get(&transfer_rc);
    printk("completion rc=%d\n", rc);
    if (!rc)
        printk("rx=%02x %02x\n", rx[0], rx[1]);
    return 0;
}
