#include <zaudio/audio_ctl.h>
#include <zaudio/audio_stream.h>
#include <errno.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(audio_ctl, LOG_LEVEL_DBG);

static int audio_ctl_submit(audio_ctl_t *ctl, struct k_msgq *queue, const audio_ctl_cmd_t *cmd)
{
    int ret;

    ret = k_mutex_lock(&ctl->lock, K_FOREVER);
    if(ret < 0)
    {
        return ret;
    }

    if(!ctl->accepting_commands)
    {
        k_mutex_unlock(&ctl->lock);
        return -EPERM;
    }

    ret = k_msgq_put(queue, cmd, K_NO_WAIT);

    k_mutex_unlock(&ctl->lock);

    return ret;
}

int audio_ctl_init(audio_ctl_t *ctl)
{
    if(ctl == NULL)
    {
        LOG_ERR("Audio control pointer is invalid");
        return -EINVAL;
    }

    k_msgq_init(&ctl->reader_queue, ctl->reader_queue_storage, sizeof(audio_ctl_cmd_t), AUDIO_CTL_QUEUE_DEPTH);

    k_msgq_init(&ctl->mixer_queue, ctl->mixer_queue_storage, sizeof(audio_ctl_cmd_t), AUDIO_CTL_QUEUE_DEPTH);

    k_mutex_init(&ctl->lock);

    ctl->accepting_commands = false;

    LOG_INF("Audio control initialized");

    return 0;
}

int audio_ctl_enable(audio_ctl_t *ctl)
{
    if(ctl == NULL)
    {
        return -EINVAL;
    }

    int ret = k_mutex_lock(&ctl->lock, K_FOREVER);
    if(ret < 0)
    {
        return ret;
    }

    ctl->accepting_commands = true;

    k_mutex_unlock(&ctl->lock);

    return 0;
}

int audio_ctl_disable(audio_ctl_t *ctl)
{
    if(ctl == NULL)
    {
        return -EINVAL;
    }

    int ret = k_mutex_lock(&ctl->lock, K_FOREVER);
    if(ret < 0)
    {
        return ret;
    }

    ctl->accepting_commands = false;

    k_mutex_unlock(&ctl->lock);

    return 0;
}

int audio_ctl_purge(audio_ctl_t *ctl)
{
    if(ctl == NULL)
    {
        return -EINVAL;
    }

    int ret = k_mutex_lock(&ctl->lock, K_FOREVER);
    if(ret < 0)
    {
        return ret;
    }

    if(ctl->accepting_commands)
    {
        k_mutex_unlock(&ctl->lock);
        return -EPERM;
    }

    k_msgq_purge(&ctl->reader_queue);
    k_msgq_purge(&ctl->mixer_queue);

    k_mutex_unlock(&ctl->lock);

    return 0;
}

int audio_ctl_set_stream_gain(audio_ctl_t *ctl, uint8_t stream_id, float gain, uint32_t ramp_frames)
{
    if(ctl == NULL)
    {
        LOG_ERR("Audio control pointer is invalid");
        return -EINVAL;
    }

    if(stream_id > MAX_STREAM_ID)
    {
        LOG_ERR("Invalid stream ID");
        return -EINVAL;
    }

    if(!(gain >= 0.0f && gain <= 1.0f))
    {
        LOG_ERR("Invalid stream gain");
        return -EINVAL;
    }

    audio_ctl_cmd_t cmd = {
        .type = AUDIO_CTL_SET_STREAM_GAIN,
        .stream_id = stream_id,
        .gain = gain,
        .ramp_frames = ramp_frames,
    };

    return audio_ctl_submit(ctl, &ctl->mixer_queue, &cmd);
}

int audio_ctl_set_master_gain(audio_ctl_t *ctl, float gain, uint32_t ramp_frames)
{
    if(ctl == NULL)
    {
        LOG_ERR("Audio control pointer is invalid");
        return -EINVAL;
    }

    if(!(gain >= 0.0f && gain <= 1.0f))
    {
        LOG_ERR("Invalid master gain");
        return -EINVAL;
    }

    audio_ctl_cmd_t cmd = {
        .type = AUDIO_CTL_SET_MASTER_GAIN,
        .gain = gain,
        .ramp_frames = ramp_frames,
    };

    return audio_ctl_submit(ctl, &ctl->mixer_queue, &cmd);
}

int audio_ctl_pause_stream(audio_ctl_t *ctl, uint8_t stream_id)
{
    if(ctl == NULL)
    {
        LOG_ERR("Audio control pointer is invalid");
        return -EINVAL;
    }

    if(stream_id > MAX_STREAM_ID)
    {
        LOG_ERR("Invalid stream ID");
        return -EINVAL;
    }

    audio_ctl_cmd_t cmd = {
        .type = AUDIO_CTL_PAUSE_STREAM,
        .stream_id = stream_id,
    };

    return audio_ctl_submit(ctl, &ctl->reader_queue, &cmd);
}

int audio_ctl_resume_stream(audio_ctl_t *ctl, uint8_t stream_id)
{
    if(ctl == NULL)
    {
        LOG_ERR("Audio control pointer is invalid");
        return -EINVAL;
    }

    if(stream_id > MAX_STREAM_ID)
    {
        LOG_ERR("Invalid stream ID");
        return -EINVAL;
    }

    audio_ctl_cmd_t cmd = {
        .type = AUDIO_CTL_RESUME_STREAM,
        .stream_id = stream_id,
    };

    return audio_ctl_submit(ctl, &ctl->reader_queue, &cmd);
}