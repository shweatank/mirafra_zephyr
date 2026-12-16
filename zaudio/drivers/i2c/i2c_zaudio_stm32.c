#define DT_DRV_COMPAT zaudio_stm32_i2c_v1

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/drivers/pinctrl.h>
#include <zephyr/drivers/clock_control.h>
#include <zephyr/drivers/clock_control/stm32_clock_control.h>
#include <zephyr/logging/log.h>

#include <stm32_ll_i2c.h>
#include <errno.h>

#define ZAUDIO_I2C_TIMEOUT_US 10000U

LOG_MODULE_REGISTER(zaudio_i2c, CONFIG_I2C_LOG_LEVEL);

struct zaudio_i2c_config
{
    I2C_TypeDef *i2c;
    const struct stm32_pclken *pclken;
    const struct pinctrl_dev_config *pcfg;
    uint32_t bitrate;
};

struct zaudio_i2c_data
{
    struct k_mutex lock;
    uint32_t dev_config;
    bool configured;
};

static int zaudio_i2c_configure(const struct device *dev, uint32_t config)
{
    const struct zaudio_i2c_config *cfg = dev->config;
    struct zaudio_i2c_data *data = dev->data;

    const struct device *clk =
        DEVICE_DT_GET(STM32_CLOCK_CONTROL_NODE);

    uint32_t clock_rate;
    uint32_t bitrate;
    int ret;

    if(!(config & I2C_MODE_CONTROLLER))
    {
        return -ENOTSUP;
    }

    if(config & I2C_ADDR_10_BITS)
    {
        return -ENOTSUP;
    }

    switch(I2C_SPEED_GET(config))
    {
        case I2C_SPEED_STANDARD:
            bitrate = 100000U;
            break;

        case I2C_SPEED_FAST:
            bitrate = 400000U;
            break;

        default:
            return -ENOTSUP;
    }

    ret = k_mutex_lock(&data->lock, K_FOREVER);
    if(ret < 0)
    {
        return ret;
    }

    ret = clock_control_get_rate(clk, (clock_control_subsys_t)cfg->pclken, &clock_rate);

    if(ret < 0)
    {
        k_mutex_unlock(&data->lock);
        return ret;
    }

    if(LL_I2C_IsActiveFlag_BUSY(cfg->i2c))
    {
        k_mutex_unlock(&data->lock);
        return -EBUSY;
    }

    LL_I2C_Disable(cfg->i2c);

    LL_I2C_ConfigSpeed(cfg->i2c, clock_rate, bitrate, LL_I2C_DUTYCYCLE_2);

    LL_I2C_Enable(cfg->i2c);

    data->dev_config = config;
    data->configured = true;

    printk("[CUSTOM I2C] Clock: %u Hz, Bus: %u Hz\n", clock_rate, bitrate);
    printk("[CUSTOM I2C] CR1:   0x%08x\n", cfg->i2c->CR1);
    printk("[CUSTOM I2C] CR2:   0x%08x\n", cfg->i2c->CR2);
    printk("[CUSTOM I2C] CCR:   0x%08x\n", cfg->i2c->CCR);
    printk("[CUSTOM I2C] TRISE: 0x%08x\n", cfg->i2c->TRISE);
    k_mutex_unlock(&data->lock);

    LOG_INF("I2C clock: %u Hz, bus: %u Hz", clock_rate, bitrate);

    return 0;
}

static int zaudio_i2c_get_config(const struct device *dev, uint32_t *config)
{
    struct zaudio_i2c_data *data = dev->data;
    int ret;

    if(config == NULL)
    {
        return -EINVAL;
    }

    ret = k_mutex_lock(&data->lock, K_FOREVER);
    if(ret < 0)
    {
        return ret;
    }

    if(!data->configured)
    {
        k_mutex_unlock(&data->lock);
        return -EIO;
    }

    *config = data->dev_config;

    k_mutex_unlock(&data->lock);

    return 0;
}

static int zaudio_i2c_check_errors(I2C_TypeDef *i2c)
{
    if(LL_I2C_IsActiveFlag_ARLO(i2c))
    {
        LL_I2C_ClearFlag_ARLO(i2c);
        return -EAGAIN;
    }

    if(LL_I2C_IsActiveFlag_BERR(i2c))
    {
        LL_I2C_ClearFlag_BERR(i2c);
        return -EIO;
    }

    if(LL_I2C_IsActiveFlag_AF(i2c))
    {
        LL_I2C_ClearFlag_AF(i2c);
        return -EIO;
    }

    if(LL_I2C_IsActiveFlag_OVR(i2c))
    {
        LL_I2C_ClearFlag_OVR(i2c);
        return -EIO;
    }

    return 0;
}

static int zaudio_i2c_wait_flag(I2C_TypeDef *i2c, uint32_t flag)
{
    uint32_t start = k_cycle_get_32();
    uint32_t timeout = k_us_to_cyc_ceil32(ZAUDIO_I2C_TIMEOUT_US);
    int ret;

    while(true)
    {
        ret = zaudio_i2c_check_errors(i2c);
        if(ret < 0)
        {
            return ret;
        }

        if(i2c->SR1 & flag)
        {
            return 0;
        }

        if((uint32_t)(k_cycle_get_32() - start) >= timeout)
        {
            return -ETIMEDOUT;
        }
    }
}

static int zaudio_i2c_wait_idle(I2C_TypeDef *i2c)
{
    uint32_t start = k_cycle_get_32();
    uint32_t timeout = k_us_to_cyc_ceil32(ZAUDIO_I2C_TIMEOUT_US);

    while(LL_I2C_IsActiveFlag_BUSY(i2c))
    {
        if((uint32_t)(k_cycle_get_32() - start) >= timeout)
        {
            return -EBUSY;
        }
    }

    return 0;
}

static int zaudio_i2c_start(I2C_TypeDef *i2c)
{
    LL_I2C_GenerateStartCondition(i2c);

    return zaudio_i2c_wait_flag(i2c, I2C_SR1_SB);
}

static int zaudio_i2c_send_address(I2C_TypeDef *i2c, uint16_t addr, bool read)
{
    uint8_t address = (uint8_t)(addr << 1);

    if(read)
    {
        address |= 1U;
    }

    LL_I2C_TransmitData8(i2c, address);

    return zaudio_i2c_wait_flag(i2c, I2C_SR1_ADDR);
}

static int zaudio_i2c_write(I2C_TypeDef *i2c, const uint8_t *buf, uint32_t len)
{
    int ret;

    for(uint32_t i = 0; i < len; i++)
    {
        ret = zaudio_i2c_wait_flag(i2c, I2C_SR1_TXE);
        if(ret < 0)
        {
            return ret;
        }

        LL_I2C_TransmitData8(i2c, buf[i]);
    }

    return zaudio_i2c_wait_flag(i2c, I2C_SR1_BTF);
}

static int zaudio_i2c_read_byte(I2C_TypeDef *i2c, uint8_t *buf)
{
    unsigned int key;
    int ret;

    key = irq_lock();

    LL_I2C_DisableBitPOS(i2c);

    LL_I2C_AcknowledgeNextData(i2c, LL_I2C_NACK);

    LL_I2C_ClearFlag_ADDR(i2c);

    LL_I2C_GenerateStopCondition(i2c);

    irq_unlock(key);

    ret = zaudio_i2c_wait_flag(i2c, I2C_SR1_RXNE);
    if(ret < 0)
    {
        return ret;
    }

    *buf = LL_I2C_ReceiveData8(i2c);

    LL_I2C_AcknowledgeNextData(i2c, LL_I2C_ACK);

    return 0;
}

static int zaudio_i2c_abort(I2C_TypeDef *i2c, int error)
{
    if((error != -EAGAIN) && (i2c->SR2 & I2C_SR2_MSL))
    {
        LL_I2C_GenerateStopCondition(i2c);
    }

    LL_I2C_ClearFlag_AF(i2c);
    LL_I2C_ClearFlag_BERR(i2c);
    LL_I2C_ClearFlag_ARLO(i2c);
    LL_I2C_ClearFlag_OVR(i2c);
    LL_I2C_DisableBitPOS(i2c);

    LL_I2C_AcknowledgeNextData(i2c, LL_I2C_ACK);

    return zaudio_i2c_wait_idle(i2c);
}

static int zaudio_i2c_validate_msgs(struct i2c_msg *msgs, uint8_t num_msgs, uint16_t addr)
{
    const uint8_t supported_flags =
        I2C_MSG_READ | I2C_MSG_STOP | I2C_MSG_RESTART;

    if((msgs == NULL) || (num_msgs == 0U) || (addr > 0x7FU))
    {
        return -EINVAL;
    }

    for(uint8_t i = 0; i < num_msgs; i++)
    {
        if((msgs[i].buf == NULL) || (msgs[i].len == 0U))
        {
            return -EINVAL;
        }

        if(msgs[i].flags & ~supported_flags)
        {
            return -ENOTSUP;
        }

        if(i < (num_msgs - 1U))
        {
            if(msgs[i].flags & I2C_MSG_STOP)
            {
                return -ENOTSUP;
            }
        }
        else
        {
            if(!(msgs[i].flags & I2C_MSG_STOP))
            {
                return -ENOTSUP;
            }
        }

        if(msgs[i].flags & I2C_MSG_READ)
        {
            if((msgs[i].len != 1U) || (i != (num_msgs - 1U)))
            {
                return -ENOTSUP;
            }

            if((i > 0U) && !(msgs[i].flags & I2C_MSG_RESTART))
            {
                return -EINVAL;
            }
        }
    }

    return 0;
}

static int zaudio_i2c_transfer(const struct device *dev, struct i2c_msg *msgs, uint8_t num_msgs, uint16_t addr)
{
    const struct zaudio_i2c_config *cfg = dev->config;
    struct zaudio_i2c_data *data = dev->data;

    I2C_TypeDef *i2c = cfg->i2c;

    bool read;
    int ret;
    int cleanup_ret;

    ret = zaudio_i2c_validate_msgs(msgs, num_msgs, addr);
    if(ret < 0)
    {
        return ret;
    }

    ret = k_mutex_lock(&data->lock, K_FOREVER);
    if(ret < 0)
    {
        return ret;
    }

    if(!data->configured)
    {
        ret = -EIO;
        goto exit;
    }

    ret = zaudio_i2c_wait_idle(i2c);
    if(ret < 0)
    {
        goto exit;
    }

    LL_I2C_DisableBitPOS(i2c);
    LL_I2C_AcknowledgeNextData(i2c, LL_I2C_ACK);

    for(uint8_t i = 0; i < num_msgs; i++)
    {
        read = (msgs[i].flags & I2C_MSG_READ) != 0U;

        if((i == 0U) || (msgs[i].flags & I2C_MSG_RESTART))
        {
            ret = zaudio_i2c_start(i2c);
            if(ret < 0)
            {
                goto error;
            }

            ret = zaudio_i2c_send_address(i2c, addr, read);
            if(ret < 0)
            {
                goto error;
            }

            if(!read)
            {
                LL_I2C_ClearFlag_ADDR(i2c);
            }
        }

        if(read)
        {
            ret = zaudio_i2c_read_byte(i2c, msgs[i].buf);
        }
        else
        {
            ret = zaudio_i2c_write(i2c, msgs[i].buf, msgs[i].len);
        }

        if(ret < 0)
        {
            goto error;
        }

        if(!read && (msgs[i].flags & I2C_MSG_STOP))
        {
            LL_I2C_GenerateStopCondition(i2c);
        }
    }

    ret = zaudio_i2c_wait_idle(i2c);
    if(ret < 0)
    {
        goto error;
    }

    goto exit;

error:

    LOG_ERR("I2C transfer failed: addr=0x%02x, ret=%d", addr, ret);

    cleanup_ret = zaudio_i2c_abort(i2c, ret);

    if(cleanup_ret < 0)
    {
        data->configured = false;

        LOG_ERR("I2C cleanup failed: %d", cleanup_ret);
    }

exit:

    k_mutex_unlock(&data->lock);

    return ret;
}

static int zaudio_i2c_init(const struct device *dev)
{
    printk("[CUSTOM I2C] Initialization started\n");
    const struct zaudio_i2c_config *cfg = dev->config;
    struct zaudio_i2c_data *data = dev->data;

    const struct device *clk = DEVICE_DT_GET(STM32_CLOCK_CONTROL_NODE);

    uint32_t config;
    int ret;

    if(!device_is_ready(clk))
    {
        return -ENODEV;
    }
    k_mutex_init(&data->lock);

    data->configured = false;
    ret = pinctrl_apply_state(cfg->pcfg, PINCTRL_STATE_DEFAULT);

    if(ret < 0)
    {
        return ret;
    }
    ret = clock_control_on(clk, (clock_control_subsys_t)cfg->pclken);

    if(ret < 0)
    {
        return ret;
    }

    if(cfg->bitrate == 100000U)
    {
        config = I2C_SPEED_SET(I2C_SPEED_STANDARD);
    }
    else if(cfg->bitrate == 400000U)
    {
        config = I2C_SPEED_SET(I2C_SPEED_FAST);
    }
    else
    {
        ret = -ENOTSUP;
        goto error;
    }

    config |= I2C_MODE_CONTROLLER;

    ret = zaudio_i2c_configure(dev, config);
    if(ret < 0)
    {
        goto error;
    }

    LOG_INF("Custom I2C initialized: %s", dev->name);
    printk("[CUSTOM I2C] Initialization successful\n");
    return 0;

error:
    clock_control_off(clk, (clock_control_subsys_t)cfg->pclken);

    return ret;
}

static DEVICE_API(i2c, zaudio_i2c_api) =
{
    .configure = zaudio_i2c_configure,
    .get_config = zaudio_i2c_get_config,
    .transfer = zaudio_i2c_transfer,
};

#define ZAUDIO_I2C_INIT(inst)                                      \
                                                                  \
    PINCTRL_DT_INST_DEFINE(inst);                                 \
                                                                  \
    static const struct stm32_pclken pclken_##inst[] =              \
        STM32_DT_INST_CLOCKS(inst);                                \
                                                                  \
    static const struct zaudio_i2c_config config_##inst =          \
    {                                                             \
        .i2c = (I2C_TypeDef *)DT_INST_REG_ADDR(inst),               \
        .pclken = pclken_##inst,                                   \
        .pcfg = PINCTRL_DT_INST_DEV_CONFIG_GET(inst),              \
        .bitrate = DT_INST_PROP(inst, clock_frequency),            \
    };                                                            \
                                                                  \
    static struct zaudio_i2c_data data_##inst;                      \
                                                                  \
    I2C_DEVICE_DT_INST_DEFINE(inst,                                \
                             zaudio_i2c_init,                     \
                             NULL,                                \
                             &data_##inst,                        \
                             &config_##inst,                      \
                             POST_KERNEL,                         \
                             CONFIG_I2C_INIT_PRIORITY,            \
                             &zaudio_i2c_api);

DT_INST_FOREACH_STATUS_OKAY(ZAUDIO_I2C_INIT)

