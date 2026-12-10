#ifndef AUDIO_CTL_H
#define AUDIO_CTL_H

#include <stdint.h>
#include <stdbool.h>
#include <zephyr/kernel.h>

#define AUDIO_CTL_QUEUE_DEPTH 8U

typedef enum
{
    AUDIO_CTL_SET_STREAM_GAIN,
    AUDIO_CTL_SET_MASTER_GAIN,
    AUDIO_CTL_PAUSE_STREAM,
    AUDIO_CTL_RESUME_STREAM

} audio_ctl_cmd_type_t;

typedef struct
{
    audio_ctl_cmd_type_t type;
    uint8_t stream_id;
    float gain;
    uint32_t ramp_frames;

} audio_ctl_cmd_t;

typedef struct
{
    struct k_msgq reader_queue;
    struct k_msgq mixer_queue;

    char reader_queue_storage[AUDIO_CTL_QUEUE_DEPTH * sizeof(audio_ctl_cmd_t)];
    char mixer_queue_storage[AUDIO_CTL_QUEUE_DEPTH * sizeof(audio_ctl_cmd_t)];

    struct k_mutex lock;
    bool accepting_commands;

} audio_ctl_t;

int audio_ctl_init(audio_ctl_t *ctl);

int audio_ctl_enable(audio_ctl_t *ctl);
int audio_ctl_disable(audio_ctl_t *ctl);
int audio_ctl_purge(audio_ctl_t *ctl);

int audio_ctl_set_stream_gain(audio_ctl_t *ctl, uint8_t stream_id, float gain, uint32_t ramp_frames);
int audio_ctl_set_master_gain(audio_ctl_t *ctl, float gain, uint32_t ramp_frames);

int audio_ctl_pause_stream(audio_ctl_t *ctl, uint8_t stream_id);
int audio_ctl_resume_stream(audio_ctl_t *ctl, uint8_t stream_id);

#endif