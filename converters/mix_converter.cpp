#include "mix_converter.h"
#include "../exceptions/audio_exceptions.h"
#include <algorithm>

void mix_converter::process(input_stream& input, output_stream& output, const std::vector<std::string>& parameters, const std::vector<std::unique_ptr<input_stream>>& additional_streams) {

    if (parameters.size() != 2) {
        throw invalid_parameters();
    }

    std::string file_param = parameters[0];
    if (file_param.empty() || file_param[0] != '$') {
        throw invalid_parameters();
    }

    int file_index = std::stoi(file_param.substr(1)) - 1;

    if (file_index < 0 || file_index >= static_cast<int>(additional_streams.size())) {
        throw invalid_parameters();
    }

    float mix_position = std::stof(parameters[1]);
    if (mix_position < 0) {
        throw invalid_parameters();
    }

    const uint32_t sample_rate = 44100;
    size_t mix_sample = static_cast<size_t>(mix_position * sample_rate);
    size_t current_sample = 0;

    auto& additional_stream = *additional_streams[file_index];

    while (input.has_samples() && current_sample < mix_sample) {
        output.write_sample(input.read_sample());
        ++current_sample;
    }

    while (input.has_samples() && additional_stream.has_samples()) {
        sample_type main_sample = input.read_sample();
        sample_type additional_sample = additional_stream.read_sample();

        int32_t mixed = static_cast<int32_t>(main_sample) + static_cast<int32_t>(additional_sample);
        mixed = mixed / 2;

        if (mixed > 32767) mixed = 32767;
        if (mixed < -32768) mixed = -32768;

        output.write_sample(static_cast<sample_type>(mixed));
        ++current_sample;
    }

    while (input.has_samples()) {
        output.write_sample(input.read_sample());
    }
}

std::string mix_converter::get_description() const {
    return "Mixes one audio file with another starting from a certain position";
}

std::string mix_converter::get_usage() const {
    return "mix $<file_number> <start_time_in_seconds>";
}