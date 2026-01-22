#include "mute_converter.h"
#include "../exceptions/audio_exceptions.h"
#include <algorithm>

void mute_converter::process(input_stream& input, output_stream& output, const std::vector<std::string>& parameters, const std::vector<std::unique_ptr<input_stream>>&) {
    if (parameters.size() != 2) {
        throw invalid_parameters();
    }

    float start_time = std::stof(parameters[0]);
    float end_time = std::stof(parameters[1]);

    if (start_time < 0 || end_time < 0 || end_time < start_time) {
        throw invalid_parameters();
    }

    size_t start_sample = static_cast<size_t>(start_time * wav_constants::sample_rate);
    size_t end_sample = static_cast<size_t>(end_time * wav_constants::sample_rate);
    size_t current_sample = 0;

    while (input.has_samples() && current_sample < start_sample) {
        output.write_sample(input.read_sample());
        ++current_sample;
    }

    while (input.has_samples() && current_sample < end_sample) {
        input.read_sample();
        output.write_sample(0);
        ++current_sample;
    }

    while (input.has_samples()) {
        output.write_sample(input.read_sample());
    }
}

std::string mute_converter::get_description() const {
    return "Mutes the sound for the selected period";
}

std::string mute_converter::get_usage() const {
    return "mute start_time end_time";
}