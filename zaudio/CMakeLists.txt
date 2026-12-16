cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(zaudio)

add_subdirectory(drivers)

target_include_directories(app PRIVATE include)

set(ZAUDIO_ENTRY "src/main.c" CACHE STRING "Application or validation entry point")

target_sources(app PRIVATE
    ${ZAUDIO_ENTRY}
    src/core/audio_pcm.c
    src/core/audio_mixer.c
    src/core/audio_stream.c
    src/core/audio_buffer.c
    src/core/audio_engine.c
    src/core/audio_engine_sources.c
    src/core/audio_reader_thread.c
    src/core/audio_mixer_thread.c
    src/core/audio_playback_thread.c
    src/sources/tone_source.c
    src/backends/audio_backend.c
    src/ctl/audio_ctl.c
    src/shell/audio_shell.c

    src/sources/pcm_source.c
    src/assets/voice_pcm.c
    src/assets/music_pcm.c

    src/core/audio_stats.c
)

if(CONFIG_BOARD_QEMU_X86)

    target_sources(app PRIVATE
        src/backends/simulated_backend.c
    )

elseif(CONFIG_BOARD_STM32F4_DISCO)

    target_sources(app PRIVATE
        src/backends/i2s_backend.c
    )

else()

    message(FATAL_ERROR "Unsupported ZAudio target board")

endif()
