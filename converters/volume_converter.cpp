#include "volume_converter.h"
#include "../exceptions/audio_exceptions.h"

void volume_converter::process(input_stream& input, output_stream& output, const std::vector<std::string>& parameters, const std::vector<std::unique_ptr<input_stream>>&) {
    if (parameters.size() != 1) {
        throw invalid_parameters();
    }

    float multiplier = std::stof(parameters[0]);

    if (multiplier < 0) {
        throw invalid_parameters();
    }

    while (input.has_samples()) {
        sample_type sample = input.read_sample();
        float scaled = static_cast<float>(sample) * multiplier;

        if (scaled > 32767.0f) scaled = 32767.0f;
        if (scaled < -32768.0f) scaled = -32768.0f;

        output.write_sample(static_cast<sample_type>(scaled));
    }
}

std::string volume_converter::get_description() const {
    return "changes the sound volume by the selected multiplier";
}

std::string volume_converter::get_usage() const {
    return "volume multiplier";
}