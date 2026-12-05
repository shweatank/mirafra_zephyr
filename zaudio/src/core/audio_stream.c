#include <errno.h>
#include <zaudio/audio_stream.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(audio_stream, LOG_LEVEL_DBG);


/* Initialize stream configuration and gain state */
int audio_stream_init(audio_stream_t *stream, uint8_t stream_id, audio_source_t source, float gain,
                      const pcm_config_t *pcm, input_buffer_t *buffer)
{
    if (stream == NULL)
    {
        LOG_ERR("Stream pointer is NULL");
        return -EINVAL;
    }

    if (stream_id > MAX_STREAM_ID)
    {
        LOG_ERR("Invalid stream ID: %u", stream_id);
        return -EINVAL;
    }

    if (!(source == SOURCE_TONE ||
          source == SOURCE_PCM ||
          source == SOURCE_WAV))
    {
        LOG_ERR("Invalid audio source: %d", source);
        return -EINVAL;
    }

    if (!(gain >= 0.0f && gain <= 1.0f))
    {
        LOG_ERR("Gain must be between 0.0 and 1.0");
        return -EINVAL;
    }

    if (pcm == NULL)
    {
        LOG_ERR("PCM configuration is NULL");
        return -EINVAL;
    }

    if (buffer == NULL)
    {
        LOG_ERR("Input buffer is NULL");
        return -EINVAL;
    }

    stream->stream_id = stream_id;
    stream->source = source;
    stream->pcm = pcm;
    stream->buffer = buffer;
    stream->state = STREAM_IDLE;

    audio_gain_init(&stream->gain, gain);

    LOG_INF("Stream %u initialized", stream_id);

    return 0;
}


// Prepare stream for playback
int audio_stream_open(audio_stream_t *stream)
{
    if (stream == NULL)
    {
        LOG_ERR("Stream pointer is NULL");
        return -EINVAL;
    }

    if (stream->state != STREAM_IDLE)
    {
        LOG_ERR("Cannot open stream %u in state %d",
                stream->stream_id, stream->state);
        return -EPERM;
    }

    /* TODO: Prepare audio source */

    stream->state = STREAM_STOP;

    LOG_INF("Stream %u opened successfully", stream->stream_id);

    return 0;
}


// Release stream source resources
int audio_stream_close(audio_stream_t *stream)
{
    if (stream == NULL)
    {
        LOG_ERR("Stream pointer is NULL");
        return -EINVAL;
    }

    if (stream->state != STREAM_STOP)
    {
        LOG_ERR("Cannot close stream %u in state %d",
                stream->stream_id, stream->state);
        return -EPERM;
    }

    /* TODO: Release audio source resources */

    stream->state = STREAM_IDLE;

    LOG_INF("Stream %u closed successfully", stream->stream_id);

    return 0;
}


// Start stream playback 
int audio_stream_start(audio_stream_t *stream)
{
    if (stream == NULL)
    {
        LOG_ERR("Stream pointer is NULL");
        return -EINVAL;
    }

    if (stream->state != STREAM_STOP)
    {
        LOG_ERR("Cannot start stream %u in state %d",
                stream->stream_id, stream->state);
        return -EPERM;
    }

    stream->state = STREAM_PLAYING;

    LOG_INF("Stream %u started successfully", stream->stream_id);

    return 0;
}


// Stop playback and prepare for restart 
int audio_stream_stop(audio_stream_t *stream)
{
    if (stream == NULL)
    {
        LOG_ERR("Stream pointer is NULL");
        return -EINVAL;
    }

    if (stream->state != STREAM_PLAYING &&
        stream->state != STREAM_PAUSED)
    {
        LOG_ERR("Cannot stop stream %u in state %d",
                stream->stream_id, stream->state);
        return -EPERM;
    }

    /* TODO: Coordinate with reader and mixer threads */
    /* TODO: Flush pending input buffers */
    /* TODO: Reset audio source position */

    stream->state = STREAM_STOP;

    LOG_INF("Stream %u stopped successfully", stream->stream_id);

    return 0;
}


// Pause playback while preserving source position 
int audio_stream_pause(audio_stream_t *stream)
{
    if (stream == NULL)
    {
        LOG_ERR("Stream pointer is NULL");
        return -EINVAL;
    }

    if (stream->state != STREAM_PLAYING)
    {
        LOG_ERR("Cannot pause stream %u in state %d",
                stream->stream_id, stream->state);
        return -EPERM;
    }

    stream->state = STREAM_PAUSED;

    LOG_INF("Stream %u paused successfully", stream->stream_id);

    return 0;
}

// Update stream gain with optional ramping
int audio_stream_resume(audio_stream_t *stream)
{
    if (stream == NULL)
    {
        LOG_ERR("Stream pointer is NULL");
        return -EINVAL;
    }

    if (stream->state != STREAM_PAUSED)
    {
        LOG_ERR("Cannot resume stream %u in state %d",
                stream->stream_id, stream->state);
        return -EPERM;
    }

    stream->state = STREAM_PLAYING;

    LOG_INF("Stream %u resumed successfully", stream->stream_id);

    return 0;
}

// Resume playback from the preserved position
int audio_stream_set_gain(audio_stream_t *stream, float gain, uint32_t ramp_frames)
{
    if (stream == NULL)
    {
        LOG_ERR("Stream pointer is NULL");
        return -EINVAL;
    }

    if (!(gain >= 0.0f && gain <= 1.0f))
    {
        LOG_ERR("Gain must be between 0.0 and 1.0");
        return -EINVAL;
    }

    audio_gain_set_target(&stream->gain, gain, ramp_frames);

    LOG_DBG("Stream %u gain updated, ramp frames: %u",
            stream->stream_id, (unsigned int)ramp_frames);

    return 0;
}
