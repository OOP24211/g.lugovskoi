#pragma once

#include <fstream>
#include <string>
#include "wav_info.h"
#include "../streams/audio_stream.h"

class wav_reader : public input_stream {
public:
    explicit wav_reader(const std::string& filename);
    ~wav_reader() override;

    sample_type read_sample() override;
    bool has_samples() const override;
    float get_duration() const override;
    size_t get_sample_count() const override;
    void skip(size_t samples) override;

private:
    std::ifstream file;
    wav_header header;
    size_t samples_read;
    size_t total_samples;

    void validate_header();
    void read_header();
    void skip_extra_chunks();
};