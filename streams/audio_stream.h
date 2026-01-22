#pragma once

#include <cstdint>
#include "../audio/wav_info.h"

class input_stream {
public:
    virtual ~input_stream() = default;
    virtual sample_type read_sample() = 0;
    virtual bool has_samples() const = 0;
    virtual float get_duration() const = 0;
    virtual size_t get_sample_count() const = 0;
    virtual void skip(size_t samples) = 0;
};

class output_stream {
public:
    virtual ~output_stream() = default;
    virtual void write_sample(sample_type sample) = 0;
    virtual void write(const char* data, size_t size) = 0;
};