#include "audio_engine_internal.h"
#include <zephyr/logging/log.h>
#include <errno.h>
#include <string.h>

LOG_MODULE_DECLARE(audio_engine, LOG_LEVEL_DBG);

static void audio_engine_process_mixer_commands(audio_engine_t *engine)
{
    audio_ctl_cmd_t cmd;
    int ret;

    for(uint32_t i = 0; i < AUDIO_CTL_QUEUE_DEPTH; i++)
    {
        ret = k_msgq_get(&engine->ctl.mixer_queue, &cmd, K_NO_WAIT);
        if(ret < 0)
        {
            break;
        }

        switch(cmd.type)
        {
            case AUDIO_CTL_SET_STREAM_GAIN:
            {
                if(cmd.stream_id >= AUDIO_MAX_STREAMS)
                {
                    ret = -EINVAL;
                    break;
                }

                ret = audio_stream_set_gain(&engine->stream[cmd.stream_id], cmd.gain, cmd.ramp_frames);
                break;
            }

            case AUDIO_CTL_SET_MASTER_GAIN:
            {
                if(!(cmd.gain >= 0.0f && cmd.gain <= 1.0f))
                {
                    ret = -EINVAL;
                    break;
                }

                audio_gain_set_target(&engine->master_gain, cmd.gain, cmd.ramp_frames);

                ret = 0;
                break;
            }

            default:
            {
                ret = -EINVAL;
                break;
            }
        }

        if(ret < 0)
        {
            LOG_WRN("Mixer command %d failed: %d", cmd.type, ret);
        }
    }
}

void audio_mixer_thread(void *p1, void *p2, void *p3)
{
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);

    audio_engine_t *engine = p1;

    int16_t *input_blocks[AUDIO_MAX_STREAMS] = {NULL};
    const int16_t *mix_inputs[AUDIO_MAX_STREAMS] = {NULL};

    int16_t *output_block = NULL;

    audio_gain_state_t *stream_gains[AUDIO_MAX_STREAMS];

    int ret;

    for (int i = 0; i < AUDIO_MAX_STREAMS; i++)
    {
        stream_gains[i] = &engine->stream[i].gain;
    }

    LOG_INF("Mixer thread started");

    while (atomic_get(&engine->run_requested))
    {
        do
        {
            ret = audio_buffer_acquire_free_block(&engine->output_buffer, &output_block, K_MSEC(AUDIO_THREAD_TIMEOUT_MS));
            if(ret == -EAGAIN && atomic_get(&engine->run_requested))
            {
                atomic_inc(&engine->stats.mixer_timeouts);
            }
        } while (ret == -EAGAIN && atomic_get(&engine->run_requested));

        if (ret < 0)
        {
            if (ret != -EAGAIN || atomic_get(&engine->run_requested))
            {
                LOG_ERR("Output block acquisition failed: %d", ret);
                audio_engine_report_error(engine, ret);
            }

            goto cleanup;
        }

        if (!atomic_get(&engine->run_requested))
        {
            goto cleanup;
        }

        for (int i = 0; i < AUDIO_MAX_STREAMS; i++)
        {
            if (!atomic_get(&engine->run_requested))
            {
                goto cleanup;
            }

            do
            {
                ret = audio_buffer_acquire_ready_block(&engine->input_buffer[i], &input_blocks[i],K_MSEC(AUDIO_THREAD_TIMEOUT_MS));
                if(ret == -EAGAIN && atomic_get(&engine->run_requested))
                {
                    atomic_inc(&engine->stats.mixer_timeouts);
                }
            } while (ret == -EAGAIN && atomic_get(&engine->run_requested));

            if (ret < 0)
            {
                if (ret != -EAGAIN || atomic_get(&engine->run_requested))
                {
                    LOG_ERR("Stream %d block acquisition failed: %d", i, ret);
                    audio_engine_report_error(engine, ret);
                }
                goto cleanup;
            }
            if (!atomic_get(&engine->run_requested))
            {
                goto cleanup;
            }
            mix_inputs[i] = input_blocks[i];
        }

        audio_engine_process_mixer_commands(engine);

        uint32_t start_cycles = k_cycle_get_32();

        uint32_t clipped_samples = audio_mix_s16_gain_ramp(mix_inputs, AUDIO_MAX_STREAMS, engine->mixed_mono,
                                        engine->input_pcm.period_size, stream_gains, &engine->master_gain);

        uint32_t mix_cycles = k_cycle_get_32() - start_cycles;
        atomic_add(&engine->stats.clipped_samples, clipped_samples);

        for (int i = 0; i < AUDIO_MAX_STREAMS; i++)
        {
            audio_buffer_release_block(&engine->input_buffer[i], input_blocks[i]);
            input_blocks[i] = NULL;
            mix_inputs[i] = NULL;
        }

        if (!atomic_get(&engine->run_requested))
        {
            goto cleanup;
        }
        start_cycles = k_cycle_get_32();

        audio_pcm_mono_to_stereo(engine->mixed_mono, output_block, engine->output_pcm.period_size);

        uint32_t conversion_cycles = k_cycle_get_32() - start_cycles;

        audio_stats_record(&engine->stats, &engine->stats.mixer_profile, mix_cycles + conversion_cycles);

        if (!atomic_get(&engine->run_requested))
        {
            goto cleanup;
        }

        ret = audio_buffer_publish_filled_block(&engine->output_buffer, output_block);

        if (ret < 0)
        {
            LOG_ERR("Output block publication failed: %d", ret);
            audio_engine_report_error(engine, ret);
            goto cleanup;
        }
        output_block = NULL;
        atomic_inc(&engine->stats.mixed_blocks);
    }

cleanup:

    for (int i = 0; i < AUDIO_MAX_STREAMS; i++)
    {
        if (input_blocks[i] != NULL)
        {
            audio_buffer_release_block(&engine->input_buffer[i], input_blocks[i]);
            input_blocks[i] = NULL;
            mix_inputs[i] = NULL;
        }
    }

    if (output_block != NULL)
    {
        audio_buffer_release_block(&engine->output_buffer, output_block);
        output_block = NULL;
    }

    LOG_INF("Mixer thread exited");
}
