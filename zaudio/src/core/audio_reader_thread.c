#include "audio_engine_internal.h"
#include <zephyr/logging/log.h>
#include <errno.h>
#include <string.h>

LOG_MODULE_DECLARE(audio_engine, LOG_LEVEL_DBG);

static void audio_engine_process_reader_commands(audio_engine_t *engine)
{
    audio_ctl_cmd_t cmd;
    int ret;

    for(uint32_t i = 0; i < AUDIO_CTL_QUEUE_DEPTH; i++)
    {
        ret = k_msgq_get(&engine->ctl.reader_queue, &cmd, K_NO_WAIT);
        if(ret < 0)
        {
            break;
        }

        if(cmd.stream_id >= AUDIO_MAX_STREAMS)
        {
            LOG_ERR("Invalid stream ID");
            continue;
        }

        switch(cmd.type)
        {
            case AUDIO_CTL_PAUSE_STREAM:
            {
                ret = audio_stream_pause(&engine->stream[cmd.stream_id]);
                break;
            }

            case AUDIO_CTL_RESUME_STREAM:
            {
                ret = audio_stream_resume(&engine->stream[cmd.stream_id]);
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
            LOG_WRN("Reader command %d failed: %d", cmd.type, ret);
        }
    }
}

void audio_reader_thread(void *p1, void *p2, void *p3)
{
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);
    audio_engine_t *engine = p1;
    int16_t *block = NULL;
    int ret;

    while (atomic_get(&engine->run_requested))
    {
        audio_engine_process_reader_commands(engine);
        for(int i = 0; i < AUDIO_MAX_STREAMS; i++)
        {
            if (!atomic_get(&engine->run_requested))
            {
                return;
            }
            do
            {
                ret = audio_buffer_acquire_free_block( &engine->input_buffer[i], &block, K_MSEC(AUDIO_THREAD_TIMEOUT_MS));
                if(ret == -EAGAIN && atomic_get(&engine->run_requested))
                {
                    atomic_inc(&engine->stats.reader_timeouts);
                }
            } while (ret == -EAGAIN && atomic_get(&engine->run_requested));

            if (ret < 0)
            {
                if (ret != -EAGAIN || atomic_get(&engine->run_requested))
                {
                    LOG_ERR("Input block acquisition failed: %d", ret);
                    audio_engine_report_error(engine, ret);
                }

                return;
            }
            if (!atomic_get(&engine->run_requested))
            {
                audio_buffer_release_block( &engine->input_buffer[i], block);

                return;
            }
            if(ret == 0)
            {
                uint32_t start_cycles = k_cycle_get_32();
            
                if(engine->stream[i].state == STREAM_PLAYING)
                {
                    ret = audio_engine_source_read( engine, i, block, AUDIO_BLOCK_SAMPLES);
                    
                    if(ret < 0)
                    {
                        audio_buffer_release_block(&engine->input_buffer[i], block);
                        LOG_ERR("Source reading failed: %d", ret);
                        audio_engine_report_error(engine, ret);
                        
                        return;
                    }
                }
                else
                {
                    memset(block, 0, AUDIO_INPUT_BLOCK_BYTES);
                }
            
                uint32_t elapsed_cycles = k_cycle_get_32() - start_cycles;
                audio_stats_record(&engine->stats, &engine->stats.reader_profile, elapsed_cycles);
                ret = audio_buffer_publish_filled_block( &engine->input_buffer[i], block);
                
                if(ret < 0)
                {
                    audio_buffer_release_block(&engine->input_buffer[i], block);
                    LOG_ERR("Input block publication failed: %d", ret);
                    audio_engine_report_error(engine, ret);
                    
                    return;
                }
            
                atomic_inc(&engine->stats.input_blocks[i]);
            }
            block = NULL;
        }
    }
}
