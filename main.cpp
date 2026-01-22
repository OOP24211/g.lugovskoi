#include <iostream>
#include <vector>
#include <string>
#include "exceptions/audio_exceptions.h"
#include "config/config_parser.h"
#include "converters/converter_factory.h"
#include "processing/audio_processor.h"

void print_help(const converter_factory& factory) {
    std::cout << "Sound Processor\n\n";
    std::cout << "Usage: sound_processor -c config.txt output.wav input1.wav input2.wav ...\n\n";
    std::cout << factory.get_help();
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Error: No arguments \n";
        return 1;
    }

    std::string first_arg = argv[1];
    if (first_arg == "-h" || first_arg == "--help") {
        converter_factory factory;
        print_help(factory);
        return 0;
    }

    try {
        if (argc < 5) {
            throw invalid_parameters();
        }

        std::string config_file;
        std::string output_file;
        std::vector<std::string> input_files;

        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "-c" && i + 1 < argc) {
                config_file = argv[++i];
            } else if (output_file.empty()) {
                output_file = arg;
            } else {
                input_files.push_back(arg);
            }
        }

        if (config_file.empty() || output_file.empty() || input_files.empty()) {
            throw invalid_parameters();
        }

        converter_factory factory;
        config_parser parser;
        parser.parse(config_file);

        audio_processor processor(factory, parser.get_commands());
        processor.process(input_files, output_file);

        std::cout << "Completed\n";

    } catch (const audio_exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return e.get_error_code();
    } catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << "\n";
        return 100;
    }

    return 0;
}