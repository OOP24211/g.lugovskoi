#pragma once

#include <vector>
#include <string>
#include <memory>
#include "../streams/audio_stream.h"

class audio_converter {
public:
    virtual ~audio_converter() = default;

    virtual void process(input_stream& input, output_stream& output, const std::vector<std::string>& parameters, const std::vector<std::unique_ptr<input_stream>>& additional_streams) = 0;
    virtual std::string get_description() const = 0;
    virtual std::string get_usage() const = 0;
};