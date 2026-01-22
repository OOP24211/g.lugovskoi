#include "audio_processor.h"
#include "../exceptions/audio_exceptions.h"
#include "../audio/wav_reader.h"
#include "../audio/wav_writer.h"
#include <filesystem>
#include <algorithm>

void audio_processor::process(const std::vector<std::string>& input_files, const std::string& output_file) {

    if (input_files.empty()) {
        throw invalid_parameters();
    }

    std::vector<std::unique_ptr<input_stream>> all_input_streams;
    for (size_t i = 0; i < input_files.size(); ++i) {
        all_input_streams.push_back(std::make_unique<wav_reader>(input_files[i]));
    }

    std::string temp_file1 = "temp1.wav";
    std::string temp_file2 = "temp2.wav";

    try {
        if (std::filesystem::exists(temp_file1)) {
            std::filesystem::remove(temp_file1);
        }
        if (std::filesystem::exists(temp_file2)) {
            std::filesystem::remove(temp_file2);
        }
    } catch (...) {
    }

    try {
        std::filesystem::copy(input_files[0], temp_file1);
    } catch (const std::filesystem::filesystem_error& e) {
        throw io_error();
    }

    std::string current_input = temp_file1;
    std::string current_output = temp_file2;

    for (size_t i = 0; i < commands.size(); ++i) {
        const auto& cmd = commands[i];

        auto converter = factory.create_converter(cmd.name);
        if (!converter) {
            throw unknown_command();
        }

        std::unique_ptr<wav_reader> input = std::make_unique<wav_reader>(current_input);
        std::unique_ptr<wav_writer> output = std::make_unique<wav_writer>(current_output);

        converter->process(*input, *output, cmd.parameters, all_input_streams);

        input.reset();
        output.reset();

        std::swap(current_input, current_output);

        if (std::filesystem::exists(current_output)) {
            try {
                std::filesystem::remove(current_output);
            } catch (...) {
            }
        }
    }

    try {
        if (std::filesystem::exists(output_file)) {
            std::filesystem::remove(output_file);
        }
        std::filesystem::rename(current_input, output_file);
    } catch (const std::filesystem::filesystem_error& e) {
        throw io_error();
    }
}