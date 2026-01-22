#pragma once

#include <map>
#include <string>
#include <memory>
#include <functional>
#include "converter_base.h"

class converter_factory {
public:
    converter_factory();

    std::unique_ptr<audio_converter> create_converter(const std::string& name) const;
    std::string get_help() const;
    bool has_converter(const std::string& name) const;

private:
    std::map<std::string, std::function<std::unique_ptr<audio_converter>()>> converter_creators;
};