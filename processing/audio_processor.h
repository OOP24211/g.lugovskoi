#pragma once

#include <vector>
#include <string>
#include <memory>
#include "../converters/converter_factory.h"
#include "../config/config_parser.h"

class audio_processor {
public:
    audio_processor(const converter_factory& factory, const std::vector<command>& commands) : factory(factory), commands(commands) {}
    void process(const std::vector<std::string>& input_files, const std::string& output_file);

private:
    converter_factory factory;
    std::vector<command> commands;
};