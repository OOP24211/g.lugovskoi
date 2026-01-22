#pragma once

#include <cstdint>
#include <cstring>

constexpr uint32_t make_fourcc(char a, char b, char c, char d) {
    return static_cast<uint32_t>(a) |
           (static_cast<uint32_t>(b) << 8) |
           (static_cast<uint32_t>(c) << 16) |
           (static_cast<uint32_t>(d) << 24);
}

namespace wav_constants {
    constexpr uint32_t sample_rate = 44100;
    constexpr uint16_t bits_per_sample = 16;
    constexpr uint16_t mono_channels = 1;

    constexpr uint32_t riff_chunk_id = make_fourcc('R', 'I', 'F', 'F');
    constexpr uint32_t wave_format = make_fourcc('W', 'A', 'V', 'E');
    constexpr uint32_t fmt_chunk_id = make_fourcc('f', 'm', 't', ' ');
    constexpr uint32_t data_chunk_id = make_fourcc('d', 'a', 't', 'a');

    constexpr uint16_t pcm_format = 1;
}

struct wav_header {
    uint32_t chunk_id;
    uint32_t chunk_size;
    uint32_t format;

    uint32_t subchunk1_id;
    uint32_t subchunk1_size;
    uint16_t audio_format;
    uint16_t num_channels;
    uint32_t sample_rate;
    uint32_t byte_rate;
    uint16_t block_align;
    uint16_t bits_per_sample;

    uint32_t subchunk2_id;
    uint32_t subchunk2_size;
};

using sample_type = int16_t;