#include <zaudio/audio_shell.h>
#include <zephyr/shell/shell.h>
#include <errno.h>
#include <stdlib.h>

#define AUDIO_SHELL_RAMP_FRAMES 4800U

static audio_engine_t *audio_engine;

int audio_shell_init(audio_engine_t *engine)
{
    if(engine == NULL)
    {
        return -EINVAL;
    }
    if(engine->state != ENGINE_STOPPED ||
       engine->backend.state != BACKEND_READY)
    {
        return -EPERM;
    }
    if(audio_engine != NULL)
    {
        return -EALREADY;
    }
    audio_engine = engine;
    return 0;
}

static int audio_shell_parse_value(const char *arg, uint32_t max, uint32_t *value)
{
    char *end;
    unsigned long result;
    if(arg == NULL || value == NULL)
    {
        return -EINVAL;
    }
    if(arg[0] < '0' || arg[0] > '9')
    {
        return -EINVAL;
    }
    errno = 0;
    result = strtoul(arg, &end, 10);
    if(errno == ERANGE || *end != '\0' || result > max)
    {
        return -EINVAL;
    }
    *value = (uint32_t)result;
    return 0;
}

static int audio_shell_result(const struct shell *sh, int ret, const char *message)
{
    if(ret < 0)
    {
        shell_error(sh, "Operation failed: %d", ret);
        return ret;
    }
    shell_print(sh, "%s", message);
    return 0;
}

static int cmd_audio_start(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);
    if(audio_engine == NULL)
    {
        return -ENODEV;
    }
    int ret = audio_engine_start(audio_engine);
    return audio_shell_result(sh, ret, "Audio engine started");
}

static int cmd_audio_stop(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);
    if(audio_engine == NULL)
    {
        return -ENODEV;
    }
    int ret = audio_engine_stop(audio_engine);
    return audio_shell_result(sh, ret, "Audio engine stopped");
}

static int cmd_audio_gain(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    uint32_t stream_id;
    uint32_t gain;
    if(audio_engine == NULL)
    {
        return -ENODEV;
    }
    int ret = audio_shell_parse_value(argv[1], AUDIO_MAX_STREAMS - 1U, &stream_id);
    if(ret < 0)
    {
        shell_error(sh, "Invalid stream ID");
        return ret;
    }
    ret = audio_shell_parse_value(argv[2], 100U, &gain);
    if(ret < 0)
    {
        shell_error(sh, "Gain must be between 0 and 100");
        return ret;
    }
    ret = audio_ctl_set_stream_gain(&audio_engine->ctl, (uint8_t)stream_id, (float)gain / 100.0f, AUDIO_SHELL_RAMP_FRAMES);
    return audio_shell_result(sh, ret, "Stream gain command queued");
}

static int cmd_audio_master(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    uint32_t gain;
    if(audio_engine == NULL)
    {
        return -ENODEV;
    }
    int ret = audio_shell_parse_value(argv[1], 100U, &gain);
    if(ret < 0)
    {
        shell_error(sh, "Gain must be between 0 and 100");
        return ret;
    }
    ret = audio_ctl_set_master_gain(&audio_engine->ctl, (float)gain / 100.0f, AUDIO_SHELL_RAMP_FRAMES);
    return audio_shell_result(sh, ret, "Master gain command queued");
}

static int cmd_audio_pause(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    uint32_t stream_id;
    if(audio_engine == NULL)
    {
        return -ENODEV;
    }
    int ret = audio_shell_parse_value(argv[1], AUDIO_MAX_STREAMS - 1U, &stream_id);
    if(ret < 0)
    {
        shell_error(sh, "Invalid stream ID");
        return ret;
    }
    ret = audio_ctl_pause_stream(&audio_engine->ctl, (uint8_t)stream_id);
    return audio_shell_result(sh, ret, "Pause command queued");
}

static int cmd_audio_resume(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    uint32_t stream_id;
    if(audio_engine == NULL)
    {
        return -ENODEV;
    }
    int ret = audio_shell_parse_value(argv[1], AUDIO_MAX_STREAMS - 1U, &stream_id);
    if(ret < 0)
    {
        shell_error(sh, "Invalid stream ID");
        return ret;
    }
    ret = audio_ctl_resume_stream(&audio_engine->ctl, (uint8_t)stream_id);
    return audio_shell_result(sh, ret, "Resume command queued");
}

static int cmd_audio_status(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    if(audio_engine == NULL)
    {
        return -ENODEV;
    }
    shell_print(sh, "Engine state    : %d", audio_engine->state);
    shell_print(sh, "Run requested   : %d", (int)atomic_get(&audio_engine->run_requested));
    shell_print(sh, "Worker error    : %d", (int)atomic_get(&audio_engine->worker_error));
    shell_print(sh, "Sample rate     : %u Hz", AUDIO_SAMPLE_RATE);
    shell_print(sh, "Streams         : %u", AUDIO_MAX_STREAMS);
    shell_print(sh, "Reader commands : %u", k_msgq_num_used_get(&audio_engine->ctl.reader_queue));
    shell_print(sh, "Mixer commands  : %u", k_msgq_num_used_get(&audio_engine->ctl.mixer_queue));
    return 0;
}

SHELL_STATIC_SUBCMD_SET_CREATE(audio_commands,
    SHELL_CMD_ARG(start, NULL, "Start audio engine", cmd_audio_start, 1, 0),
    SHELL_CMD_ARG(stop, NULL, "Stop audio engine", cmd_audio_stop, 1, 0),
    SHELL_CMD_ARG(gain, NULL, "Set stream gain: gain <id> <0-100>", cmd_audio_gain, 3, 0),
    SHELL_CMD_ARG(master, NULL, "Set master gain: master <0-100>", cmd_audio_master, 2, 0),
    SHELL_CMD_ARG(pause, NULL, "Pause stream: pause <id>", cmd_audio_pause, 2, 0),
    SHELL_CMD_ARG(resume, NULL, "Resume stream: resume <id>", cmd_audio_resume, 2, 0),
    SHELL_CMD_ARG(status, NULL, "Display audio engine status", cmd_audio_status, 1, 0),
    SHELL_SUBCMD_SET_END
);

SHELL_CMD_REGISTER(audio, &audio_commands, "ZAudio control commands", NULL);