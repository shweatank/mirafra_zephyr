/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/spi.h>
#include <string.h>
#include <errno.h>
static const struct spi_dt_spec bus=SPI_DT_SPEC_GET(DT_NODELABEL(td_loop), SPI_WORD_SET(8) | SPI_TRANSFER_MSB, 0);
int main(void)
{
    if (!spi_is_ready_dt(&bus)) { return -ENODEV; }
    uint8_t tx[96], rx[96]={0};
    for (size_t i=0;i<sizeof(tx);++i) { tx[i]=(uint8_t)i; }
    const struct spi_buf txb={.buf=tx, .len=sizeof(tx)};
    const struct spi_buf rxb={.buf=rx, .len=sizeof(rx)};
    const struct spi_buf_set txs={.buffers=&txb, .count=1};
    const struct spi_buf_set rxs={.buffers=&rxb, .count=1};
    int rc=spi_transceive_dt(&bus,&txs,&rxs);
    printk("SPI rc=%d match=%d bytes=%u\n",rc,!rc && !memcmp(tx,rx,sizeof(tx)),(unsigned)sizeof(tx));
    if (!rc) {
        for (size_t i=0;i<sizeof(tx);++i) {
            if (tx[i]!=rx[i]) { printk("first mismatch=%u\n", (unsigned)i); return -EIO; }
        }
    }
    return rc;
}
