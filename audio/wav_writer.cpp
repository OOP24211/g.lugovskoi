#include "wav_writer.h"
#include "../exceptions/audio_exceptions.h"
#include <cstring>

wav_writer::wav_writer(const std::string& filename) : file(filename, std::ios::binary), samples_written(0) {

    if (!file.is_open()) {
        throw io_error();
    }

    write_header();
}

wav_writer::~wav_writer() {
    if (file.is_open()) {
        update_header();
        file.close();
    }
}

void wav_writer::write_header() {
    wav_header temp_header = {};

    temp_header.chunk_id = wav_constants::riff_chunk_id;
    temp_header.format = wav_constants::wave_format;
    temp_header.subchunk1_id = wav_constants::fmt_chunk_id;
    temp_header.subchunk2_id = wav_constants::data_chunk_id;

    temp_header.subchunk1_size = 16;
    temp_header.audio_format = wav_constants::pcm_format;
    temp_header.num_channels = wav_constants::mono_channels;
    temp_header.sample_rate = wav_constants::sample_rate;
    temp_header.bits_per_sample = wav_constants::bits_per_sample;
    temp_header.block_align = temp_header.num_channels * (temp_header.bits_per_sample / 8);
    temp_header.byte_rate = temp_header.sample_rate * temp_header.block_align;

    temp_header.chunk_size = 36;
    temp_header.subchunk2_size = 0;

    file.seekp(0);
    file.write(reinterpret_cast<const char*>(&temp_header), sizeof(temp_header));
}

void wav_writer::update_header() {
    uint32_t data_size = samples_written * sizeof(sample_type);
    uint32_t file_size = 36 + data_size;

    file.seekp(0);

    wav_header temp_header = {};

    temp_header.chunk_id = wav_constants::riff_chunk_id;
    temp_header.chunk_size = file_size - 8;
    temp_header.format = wav_constants::wave_format;
    temp_header.subchunk1_id = wav_constants::fmt_chunk_id;
    temp_header.subchunk1_size = 16;
    temp_header.audio_format = wav_constants::pcm_format;
    temp_header.num_channels = wav_constants::mono_channels;
    temp_header.sample_rate = wav_constants::sample_rate;
    temp_header.bits_per_sample = wav_constants::bits_per_sample;
    temp_header.block_align = temp_header.num_channels * (temp_header.bits_per_sample / 8);
    temp_header.byte_rate = temp_header.sample_rate * temp_header.block_align;
    temp_header.subchunk2_id = wav_constants::data_chunk_id;
    temp_header.subchunk2_size = data_size;

    file.write(reinterpret_cast<const char*>(&temp_header), sizeof(temp_header));
}

void wav_writer::write_sample(sample_type sample) {
    file.write(reinterpret_cast<const char*>(&sample), sizeof(sample));
    ++samples_written;
}

void wav_writer::write(const char* data, size_t size) {
    file.write(data, size);
    samples_written += size / sizeof(sample_type);
}