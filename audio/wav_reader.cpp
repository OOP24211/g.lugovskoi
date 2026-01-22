#include "wav_reader.h"
#include "../exceptions/audio_exceptions.h"
#include <cstring>

wav_reader::wav_reader(const std::string& filename) : file(filename, std::ios::binary), samples_read(0) {

    if (!file.is_open()) {
        throw io_error();
    }
    read_header();
    validate_header();
    total_samples = header.subchunk2_size / (header.bits_per_sample / 8) / header.num_channels;
}

wav_reader::~wav_reader() {
    if (file.is_open()) {
        file.close();
    }
}

void wav_reader::read_header() {
    file.read(reinterpret_cast<char*>(&header), offsetof(wav_header, subchunk2_id));

    if (file.gcount() != offsetof(wav_header, subchunk2_id)) {
        throw incorrect_wav_format();
    }

    if (header.chunk_id != wav_constants::riff_chunk_id) {
        throw incorrect_wav_format();
    }

    if (header.format != wav_constants::wave_format) {
        throw incorrect_wav_format();
    }

    if (header.subchunk1_id != wav_constants::fmt_chunk_id) {
        throw incorrect_wav_format();
    }

    skip_extra_chunks();
}

void wav_reader::skip_extra_chunks() {
    uint32_t chunk_id;
    uint32_t chunk_size;
    while (file) {

        file.read(reinterpret_cast<char*>(&chunk_id), 4);
        if (!file || file.gcount() != 4) {
            break;
        }

        file.read(reinterpret_cast<char*>(&chunk_size), 4);
        if (!file || file.gcount() != 4) {
            break;
        }

        if (chunk_id == wav_constants::data_chunk_id) {
            header.subchunk2_id = chunk_id;
            header.subchunk2_size = chunk_size;
            return;
        }

        file.seekg(chunk_size, std::ios::cur);

        if (chunk_size % 2 != 0) {
            file.seekg(1, std::ios::cur);
        }
    }

    throw incorrect_wav_format();
}

void wav_reader::validate_header() {
    if (header.audio_format != wav_constants::pcm_format) {
        throw incorrect_wav_format();
    }

    if (header.num_channels != wav_constants::mono_channels) {
        throw incorrect_wav_format();
    }

    if (header.sample_rate != wav_constants::sample_rate) {
        throw incorrect_wav_format();
    }

    if (header.bits_per_sample != wav_constants::bits_per_sample) {
        throw incorrect_wav_format();
    }
}

sample_type wav_reader::read_sample() {
    sample_type sample;
    file.read(reinterpret_cast<char*>(&sample), sizeof(sample));
    ++samples_read;
    return sample;
}

bool wav_reader::has_samples() const {
    return samples_read < total_samples && !file.eof();
}

float wav_reader::get_duration() const {
    return static_cast<float>(total_samples) / header.sample_rate;
}

size_t wav_reader::get_sample_count() const {
    return total_samples;
}

void wav_reader::skip(size_t samples) {
    file.seekg(samples * sizeof(sample_type), std::ios::cur);
    samples_read += samples;
}