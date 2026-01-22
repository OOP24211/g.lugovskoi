#pragma once

#include "converter_base.h"

class volume_converter : public audio_converter {
public:
    void process(input_stream& input, output_stream& output, const std::vector<std::string>& parameters, const std::vector<std::unique_ptr<input_stream>>& additional_streams) override;
    std::string get_description() const override;
    std::string get_usage() const override;
};
