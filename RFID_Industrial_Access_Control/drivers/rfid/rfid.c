#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/spi.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>
#include <stdint.h>
#include <errno.h>
#include "rfid.h"
/* MFRC522 registers */

#define MFRC522_COMMAND_REG       0x01
#define MFRC522_COM_IRQ_REG       0x04
#define MFRC522_ERROR_REG         0x06
#define MFRC522_FIFO_DATA_REG     0x09
#define MFRC522_FIFO_LEVEL_REG    0x0A
#define MFRC522_CONTROL_REG       0x0C
#define MFRC522_BIT_FRAMING_REG   0x0D
#define MFRC522_COLL_REG          0x0E

#define MFRC522_MODE_REG          0x11
#define MFRC522_TX_MODE_REG       0x12
#define MFRC522_RX_MODE_REG       0x13
#define MFRC522_TX_CONTROL_REG    0x14
#define MFRC522_TX_ASK_REG        0x15

#define MFRC522_MOD_WIDTH_REG     0x24
#define MFRC522_TMODE_REG         0x2A
#define MFRC522_TPRESCALER_REG    0x2B
#define MFRC522_TRELOAD_REG_H     0x2C
#define MFRC522_TRELOAD_REG_L     0x2D

#define MFRC522_VERSION_REG       0x37

/* MFRC522 commands */

#define MFRC522_IDLE              0x00
#define MFRC522_TRANSCEIVE        0x0C
#define MFRC522_SOFT_RESET        0x0F

/* RFID card commands */

#define PICC_REQA                 0x26
#define PICC_ANTICOLL             0x93

#define USER_NODE DT_PATH(zephyr_user)

/* SPI device */

static const struct device *spi_dev =
    DEVICE_DT_GET(DT_NODELABEL(spi1));

/* Chip select GPIO */

static const struct gpio_dt_spec rfid_cs =
    GPIO_DT_SPEC_GET(USER_NODE, rfid_cs_gpios);

/* Reset GPIO */

static const struct gpio_dt_spec rfid_reset =
    GPIO_DT_SPEC_GET(USER_NODE, rfid_reset_gpios);

/* SPI configuration */

static const struct spi_config spi_cfg = {
    .frequency = 125000,

    .operation = SPI_OP_MODE_MASTER |
                 SPI_WORD_SET(8) |
                 SPI_TRANSFER_MSB,

    .slave = 0,
};

/* ==================================================
 * Write MFRC522 register
 * ================================================== */

static int rfid_write_reg(uint8_t reg, uint8_t value)
{
    int ret;
    int cs_ret;

    uint8_t tx_data[2];

    tx_data[0] = (reg << 1) & 0x7E;
    tx_data[1] = value;

    struct spi_buf tx_buf = {
        .buf = tx_data,
        .len = sizeof(tx_data)
    };

    struct spi_buf_set tx_set = {
        .buffers = &tx_buf,
        .count = 1
    };

    /* Assert chip select */

    ret = gpio_pin_set_dt(&rfid_cs, 1);

    if (ret < 0)
        return ret;

    ret = spi_write(spi_dev, &spi_cfg, &tx_set);

    /* Deassert chip select */

    cs_ret = gpio_pin_set_dt(&rfid_cs, 0);

    if (ret < 0)
        return ret;

    return cs_ret;
}

/* ==================================================
 * Read MFRC522 register
 * ================================================== */

static int rfid_read_reg(uint8_t reg, uint8_t *value)
{
    int ret;
    int cs_ret;

    uint8_t tx_data[2];
    uint8_t rx_data[2] = {0};

    tx_data[0] = ((reg << 1) & 0x7E) | 0x80;
    tx_data[1] = 0x00;

    struct spi_buf tx_buf = {
        .buf = tx_data,
        .len = sizeof(tx_data)
    };

    struct spi_buf rx_buf = {
        .buf = rx_data,
        .len = sizeof(rx_data)
    };

    struct spi_buf_set tx_set = {
        .buffers = &tx_buf,
        .count = 1
    };

    struct spi_buf_set rx_set = {
        .buffers = &rx_buf,
        .count = 1
    };

    ret = gpio_pin_set_dt(&rfid_cs, 1);

    if (ret < 0)
        return ret;

    ret = spi_transceive(spi_dev,
                         &spi_cfg,
                         &tx_set,
                         &rx_set);

    cs_ret = gpio_pin_set_dt(&rfid_cs, 0);

    if (ret < 0)
        return ret;

    if (cs_ret < 0)
        return cs_ret;

    *value = rx_data[1];

    return 0;
}

/* ==================================================
 * Set register bits
 * ================================================== */

static int rfid_set_bits(uint8_t reg, uint8_t mask)
{
    uint8_t value;
    int ret;

    ret = rfid_read_reg(reg, &value);

    if (ret < 0)
        return ret;

    value |= mask;

    return rfid_write_reg(reg, value);
}

/* ==================================================
 * Clear register bits
 * ================================================== */

static int rfid_clear_bits(uint8_t reg, uint8_t mask)
{
    uint8_t value;
    int ret;

    ret = rfid_read_reg(reg, &value);

    if (ret < 0)
        return ret;

    value &= ~mask;

    return rfid_write_reg(reg, value);
}

/* ==================================================
 * Hardware reset
 * ================================================== */

static int rfid_hardware_reset(void)
{
    int ret;

    /* Assert reset: physical LOW */

    ret = gpio_pin_set_dt(&rfid_reset, 1);

    if (ret < 0)
        return ret;

    k_msleep(10);

    /* Release reset: physical HIGH */

    ret = gpio_pin_set_dt(&rfid_reset, 0);

    if (ret < 0)
        return ret;

    k_msleep(50);

    return 0;
}

/* ==================================================
 * RFID initialization
 * ================================================== */

static int rfid_hardware_init(void)

{
    int ret;

    if (!device_is_ready(spi_dev))
    {
        printk("SPI1 device not ready\n");
        return -ENODEV;
    }

    if (!gpio_is_ready_dt(&rfid_cs))
    {
        printk("CS GPIO not ready\n");
        return -ENODEV;
    }

    if (!gpio_is_ready_dt(&rfid_reset))
    {
        printk("Reset GPIO not ready\n");
        return -ENODEV;
    }

    ret = gpio_pin_configure_dt(&rfid_cs,
                                GPIO_OUTPUT_INACTIVE);

    if (ret < 0)
        return ret;

    ret = gpio_pin_configure_dt(&rfid_reset,
                                GPIO_OUTPUT_INACTIVE);

    if (ret < 0)
        return ret;

    /* Hardware reset */

    ret = rfid_hardware_reset();

    if (ret < 0)
        return ret;

    /* Software reset */

    ret = rfid_write_reg(MFRC522_COMMAND_REG,
                         MFRC522_SOFT_RESET);

    if (ret < 0)
        return ret;

    k_msleep(100);

    printk("SPI and GPIO initialized\n");

    return 0;
}

/* ==================================================
 * RFID antenna initialization
 * ================================================== */

static int rfid_antenna_init(void)
{
    int ret;
    uint8_t value;

    const uint8_t config[][2] = {
        {MFRC522_TX_MODE_REG,      0x00},
        {MFRC522_RX_MODE_REG,      0x00},
        {MFRC522_MOD_WIDTH_REG,    0x26},
        {MFRC522_TMODE_REG,        0x80},
        {MFRC522_TPRESCALER_REG,   0xA9},
        {MFRC522_TRELOAD_REG_H,    0x03},
        {MFRC522_TRELOAD_REG_L,    0xE8},
        {MFRC522_TX_ASK_REG,       0x40},
        {MFRC522_MODE_REG,         0x3D}
    };

    for (size_t i = 0;
         i < sizeof(config) / sizeof(config[0]);
         i++)
    {
        ret = rfid_write_reg(config[i][0],
                             config[i][1]);

        if (ret < 0)
            return ret;
    }

    /* Enable TX1 and TX2 antenna outputs */

    ret = rfid_set_bits(MFRC522_TX_CONTROL_REG,
                         0x03);

    if (ret < 0)
        return ret;

    ret = rfid_read_reg(MFRC522_TX_CONTROL_REG,
                        &value);

    if (ret < 0)
        return ret;

    printk("TxControlReg: 0x%02X\n", value);

    if ((value & 0x03) != 0x03)
    {
        printk("Antenna enable failed\n");
        return -EIO;
    }

    printk("Antenna outputs enabled\n");

    k_msleep(10);

    return 0;
}

/* ==================================================
 * RFID transmit and receive
 * ================================================== */

static int rfid_transceive(const uint8_t *tx,
                           uint8_t tx_len,
                           uint8_t *rx,
                           uint8_t rx_capacity,
                           uint8_t *rx_len,
                           uint8_t tx_bits,
                           uint8_t *rx_last_bits)
{
    uint8_t irq;
    uint8_t error;
    uint8_t fifo_count;
    uint8_t control;

    int ret;
    int cleanup_ret;
    int64_t deadline;

    *rx_len = 0;
    *rx_last_bits = 0;

    /* Stop previous command */

    ret = rfid_write_reg(MFRC522_COMMAND_REG,
                         MFRC522_IDLE);

    if (ret < 0)
        return ret;

    /* Clear interrupt flags */

    ret = rfid_write_reg(MFRC522_COM_IRQ_REG,
                         0x7F);

    if (ret < 0)
        return ret;

    /* Flush FIFO */

    ret = rfid_write_reg(MFRC522_FIFO_LEVEL_REG,
                         0x80);

    if (ret < 0)
        return ret;

    /* Load data into transmit FIFO */

    for (uint8_t i = 0; i < tx_len; i++)
    {
        ret = rfid_write_reg(MFRC522_FIFO_DATA_REG,
                             tx[i]);

        if (ret < 0)
            return ret;
    }

    /* Configure valid bits in last transmit byte */

    ret = rfid_write_reg(MFRC522_BIT_FRAMING_REG,
                         tx_bits & 0x07);

    if (ret < 0)
        return ret;

    /* Execute transceive command */

    ret = rfid_write_reg(MFRC522_COMMAND_REG,
                         MFRC522_TRANSCEIVE);

    if (ret < 0)
        goto cleanup;

    /* Start transmission */

    ret = rfid_set_bits(MFRC522_BIT_FRAMING_REG,
                         0x80);

    if (ret < 0)
        goto cleanup;

    deadline = k_uptime_get() + 50;

    /* Wait for response */

    while (1)
    {
        ret = rfid_read_reg(MFRC522_COM_IRQ_REG,
                            &irq);

        if (ret < 0)
            goto cleanup;

        /* RxIRq or IdleIRq */

        if (irq & 0x30)
            break;

        /* Timer interrupt or software timeout */

        if ((irq & 0x01) ||
            k_uptime_get() >= deadline)
        {
            ret = -ETIMEDOUT;
            goto cleanup;
        }

        k_msleep(1);
    }

    /* Check error register */

    ret = rfid_read_reg(MFRC522_ERROR_REG,
                        &error);

    if (ret < 0)
        goto cleanup;

    if (error & 0xDF)
    {
        printk("RFID ErrorReg: 0x%02X\n",
               error);

        ret = -EIO;
        goto cleanup;
    }

    /* Read number of received bytes */

    ret = rfid_read_reg(MFRC522_FIFO_LEVEL_REG,
                        &fifo_count);

    if (ret < 0)
        goto cleanup;

    fifo_count &= 0x7F;

    if (fifo_count > rx_capacity)
    {
        ret = -EMSGSIZE;
        goto cleanup;
    }

    /* Read received FIFO data */

    for (uint8_t i = 0; i < fifo_count; i++)
    {
        ret = rfid_read_reg(MFRC522_FIFO_DATA_REG,
                            &rx[i]);

        if (ret < 0)
            goto cleanup;
    }

    /* Read number of valid bits in last byte */

    ret = rfid_read_reg(MFRC522_CONTROL_REG,
                        &control);

    if (ret < 0)
        goto cleanup;

    *rx_len = fifo_count;
    *rx_last_bits = control & 0x07;

    ret = 0;

cleanup:

    /* Clear StartSend bit */

    cleanup_ret =
        rfid_clear_bits(MFRC522_BIT_FRAMING_REG,
                         0x80);

    if (ret == 0 && cleanup_ret < 0)
        ret = cleanup_ret;

    /* Return MFRC522 to idle state */

    cleanup_ret =
        rfid_write_reg(MFRC522_COMMAND_REG,
                        MFRC522_IDLE);

    if (ret == 0 && cleanup_ret < 0)
        ret = cleanup_ret;

    return ret;
}

/* ==================================================
 * Detect RFID card using REQA
 * ================================================== */

 int rfid_detect_card(uint8_t *atqa)
{
    uint8_t command = PICC_REQA;
    uint8_t rx_len;
    uint8_t rx_bits;

    int ret;

    ret = rfid_clear_bits(MFRC522_COLL_REG, 0x80);

    if (ret < 0)
        return ret;

    /* REQA is a 7-bit command */

    ret = rfid_transceive(&command,
                          1,
                          atqa,
                          2,
                          &rx_len,
                          7,
                          &rx_bits);

    if (ret < 0)
        return ret;

    /* ATQA response must contain 16 bits */

    if (rx_len != 2 || rx_bits != 0)
    {
        printk("Invalid ATQA response\n");

        return -EBADMSG;
    }

    return 0;
}

/* ==================================================
 * Read RFID card UID
 * ================================================== */

int rfid_read_uid(uint8_t *uid)
{
    uint8_t command[2] = {
        PICC_ANTICOLL,
        0x20
    };

    uint8_t response[5];

    uint8_t rx_len;
    uint8_t rx_bits;
    uint8_t bcc = 0;

    int ret;

    ret = rfid_clear_bits(MFRC522_COLL_REG,
                           0x80);

    if (ret < 0)
        return ret;

    /* Send anti-collision command */

    ret = rfid_transceive(command,
                          sizeof(command),
                          response,
                          sizeof(response),
                          &rx_len,
                          0,
                          &rx_bits);

    if (ret < 0)
        return ret;

    /* Expected response: 4 bytes + BCC */

    if (rx_len != 5 || rx_bits != 0)
    {
        printk("Invalid UID response\n");

        return -EBADMSG;
    }

    /* Calculate block check character */

    for (uint8_t i = 0; i < 4; i++)
    {
        bcc ^= response[i];
    }

    /* Verify BCC */

    if (bcc != response[4])
    {
        printk("UID BCC verification failed\n");

        return -EBADMSG;
    }

    /* Check for longer UID */

    if (response[0] == 0x88)
    {
        printk("Long UID detected\n");
        printk("Cascade selection required\n");

        return -ENOTSUP;
    }

    /* Copy UID */

    for (uint8_t i = 0; i < 4; i++)
    {
        uid[i] = response[i];
    }

    return 0;
}

int rfid_get_version(uint8_t *version)
{
    if (version == NULL)
        return -EINVAL;

    return rfid_read_reg(MFRC522_VERSION_REG,
                         version);
}

int rfid_init(void)
{
    uint8_t version;
    int ret;

    ret = rfid_hardware_init();

    if (ret < 0)
        return ret;

    ret = rfid_get_version(&version);

    if (ret < 0)
        return ret;

    printk("RFID Version: 0x%02X\n", version);

    if (version == 0x00 || version == 0xFF)
        return -EIO;

    ret = rfid_antenna_init();

    if (ret < 0)
        return ret;

    return 0;
}

