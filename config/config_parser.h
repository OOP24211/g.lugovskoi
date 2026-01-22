#pragma once

#include <vector>
#include <string>

struct command {
    std::string name;
    std::vector<std::string> parameters;
};

class config_parser {
public:
    void parse(const std::string& config_file);

    const std::vector<command>& get_commands() const {
        return commands;
    }

private:
    std::vector<command> commands;
};