#pragma once

#include <fstream>
#include <string>
#include "wav_info.h"
#include "../streams/audio_stream.h"

class wav_writer : public output_stream {
public:
    explicit wav_writer(const std::string& filename);
    ~wav_writer() override;

    void write_sample(sample_type sample) override;
    void write(const char* data, size_t size) override;

private:
    std::ofstream file;
    size_t samples_written;

    void write_header();
    void update_header();
};