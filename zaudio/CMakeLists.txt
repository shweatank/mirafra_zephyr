cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(zaudio)

target_include_directories(app PRIVATE
    include
)

target_sources(app PRIVATE
    src/main.c

    # Audio processing
    src/core/audio_mixer.c
    src/core/audio_pcm.c

    # Stream management
    src/core/audio_stream.c
    src/core/audio_buffer.c

    src/core/audio_engine.c
    src/sources/tone_source.c

    src/backends/audio_backend.c
)