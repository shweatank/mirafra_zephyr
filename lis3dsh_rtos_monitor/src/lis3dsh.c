
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/spi.h>
#include <zephyr/logging/log.h>

#include <errno.h>
#include <stddef.h>

#include "lis3dsh.h"

LOG_MODULE_REGISTER(lis3dsh, LOG_LEVEL_INF);

#define LIS3DSH_NODE DT_NODELABEL(lis3dsh)

#define WHO_AM_I       0x0F
#define CTRL_REG4      0x20
#define CTRL_REG5      0x24
#define CTRL_REG6      0x25

#define OUT_X_L        0x28
#define OUT_X_H        0x29
#define OUT_Y_L        0x2A
#define OUT_Y_H        0x2B
#define OUT_Z_L        0x2C
#define OUT_Z_H        0x2D

#define SPI_READ       0x80
#define DEVICE_ID      0x3F

static const struct spi_dt_spec sensor_spi =
    SPI_DT_SPEC_GET(LIS3DSH_NODE,
                    SPI_WORD_SET(8) | SPI_TRANSFER_MSB);

/* Read one LIS3DSH register */
static int lis3dsh_read_reg(uint8_t reg, uint8_t *value)
{
    uint8_t tx[2] = { reg | SPI_READ, 0x00 };
    uint8_t rx[2] = { 0 };

    struct spi_buf tx_buf = {
        .buf = tx,
        .len = sizeof(tx)
    };

    struct spi_buf rx_buf = {
        .buf = rx,
        .len = sizeof(rx)
    };

    const struct spi_buf_set tx_set = {
        .buffers = &tx_buf,
        .count = 1
    };

    const struct spi_buf_set rx_set = {
        .buffers = &rx_buf,
        .count = 1
    };

    int ret = spi_transceive_dt(&sensor_spi, &tx_set, &rx_set);

    if (ret == 0) {
        *value = rx[1];
    }

    return ret;
}

/* Write one LIS3DSH register */
static int lis3dsh_write_reg(uint8_t reg, uint8_t value)
{
    uint8_t tx[2] = {
        reg & 0x3F,
        value
    };

    struct spi_buf tx_buf = {
        .buf = tx,
        .len = sizeof(tx)
    };

    const struct spi_buf_set tx_set = {
        .buffers = &tx_buf,
        .count = 1
    };

    return spi_write_dt(&sensor_spi, &tx_set);
}

/* Initialize the accelerometer */
int lis3dsh_init(void)
{
    uint8_t id = 0;

    if (!spi_is_ready_dt(&sensor_spi)) {
        LOG_ERR("SPI device not ready");
        return -ENODEV;
    }

    int ret = lis3dsh_read_reg(WHO_AM_I, &id);

    if (ret != 0) {
        LOG_ERR("WHO_AM_I read failed: %d", ret);
        return ret;
    }

    LOG_INF("WHO_AM_I = 0x%02X", id);

    if (id != DEVICE_ID) {
        LOG_ERR("Incorrect LIS3DSH device ID");
        return -ENODEV;
    }

    /* 100 Hz output data rate, enable all axes, enable BDU */
    ret = lis3dsh_write_reg(CTRL_REG4, 0x6F);
    if (ret != 0) {
        return ret;
    }

    ret = lis3dsh_write_reg(CTRL_REG5, 0x00);
    if (ret != 0) {
        return ret;
    }

    ret = lis3dsh_write_reg(CTRL_REG6, 0x10);
    if (ret != 0) {
        return ret;
    }

    LOG_INF("LIS3DSH initialization successful");

    return 0;
}

/* Read X, Y and Z axis values */
int lis3dsh_read_xyz(int16_t *x, int16_t *y, int16_t *z)
{
    uint8_t xl, xh, yl, yh, zl, zh;

    if (x == NULL || y == NULL || z == NULL) {
        return -EINVAL;
    }

    int ret;

    ret = lis3dsh_read_reg(OUT_X_L, &xl);
    if (ret != 0) return ret;

    ret = lis3dsh_read_reg(OUT_X_H, &xh);
    if (ret != 0) return ret;

    ret = lis3dsh_read_reg(OUT_Y_L, &yl);
    if (ret != 0) return ret;

    ret = lis3dsh_read_reg(OUT_Y_H, &yh);
    if (ret != 0) return ret;

    ret = lis3dsh_read_reg(OUT_Z_L, &zl);
    if (ret != 0) return ret;

    ret = lis3dsh_read_reg(OUT_Z_H, &zh);
    if (ret != 0) return ret;

    *x = (int16_t)(((uint16_t)xh << 8) | xl);
    *y = (int16_t)(((uint16_t)yh << 8) | yl);
    *z = (int16_t)(((uint16_t)zh << 8) | zl);

    return 0;
}
