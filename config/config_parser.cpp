#include "config_parser.h"
#include "../exceptions/audio_exceptions.h"
#include <fstream>
#include <sstream>
#include <algorithm>

void config_parser::parse(const std::string& config_file) {
    std::ifstream file(config_file);
    if (!file.is_open()) {
        throw config_error();
    }

    commands.clear();
    std::string line;
    int line_number = 0;

    while (std::getline(file, line)) {
        line_number++;

        size_t comment_pos = line.find('#');
        if (comment_pos != std::string::npos) {
            line = line.substr(0, comment_pos);
        }

        line.erase(0, line.find_first_not_of(" \t"));
        line.erase(line.find_last_not_of(" \t") + 1);

        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        command cmd;
        iss >> cmd.name;

        std::string param;
        while (iss >> param) {
            cmd.parameters.push_back(param);
        }

        commands.push_back(cmd);
    }
}