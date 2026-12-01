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

int main(void)
{
    int rc = spi_is_ready_dt(&spi) ? spi_transceive_dt(&spi, &ts, &rs) : -ENODEV;
    printk("SPI rc=%d", rc);
    if (!rc)
        printk(" rx=%02x %02x", rx[0], rx[1]);
    printk("\n");
    return 0;
}
