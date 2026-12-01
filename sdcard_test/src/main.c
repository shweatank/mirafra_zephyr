#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/fs/fs.h>
#include <ff.h>

#define SPI_NODE DT_NODELABEL(spi1)
#define SD_NODE  DT_NODELABEL(sdhc0)

static const struct device *const spi_dev =
    DEVICE_DT_GET(SPI_NODE);

static const struct device *const sd_dev =
    DEVICE_DT_GET(SD_NODE);

static const struct gpio_dt_spec accel_cs = {
    .port = DEVICE_DT_GET(DT_NODELABEL(gpioe)),
    .pin = 3,
    .dt_flags = GPIO_ACTIVE_LOW
};

static FATFS fat_fs;

static struct fs_mount_t mount_info = {
    .type = FS_FATFS,
    .fs_data = &fat_fs,
    .mnt_point = "/SD:",
    .flags = FS_MOUNT_FLAG_NO_FORMAT
};

int main(void)
{
    int ret;

    printk("\n========================\n");
    printk("ZAudio SD Card Test\n");
    printk("========================\n");

    if (!gpio_is_ready_dt(&accel_cs)) {
        printk("GPIO not ready\n");
        return 0;
    }

    /* Keep onboard accelerometer deselected. */
    ret = gpio_pin_configure_dt(
        &accel_cs, GPIO_OUTPUT_INACTIVE);

    if (ret < 0) {
        printk("Accelerometer CS error: %d\n", ret);
        return 0;
    }

    if (!device_is_ready(spi_dev)) {
        printk("SPI1 not ready\n");
        return 0;
    }

    printk("SPI1 ready\n");

    if (!device_is_ready(sd_dev)) {
        printk("SD host not ready\n");
        return 0;
    }

    printk("SD host ready\n");

    printk("Attempting to mount SD card...\n");

    ret = fs_mount(&mount_info);

    if (ret < 0) {
        printk("SD mount failed: %d\n", ret);
        printk("Check card and connections\n");
        return 0;
    }

    printk("SD card mounted successfully!\n");

    ret = fs_unmount(&mount_info);

    printk("Unmount result: %d\n", ret);

    return 0;
}
