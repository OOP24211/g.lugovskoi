#include "converter_factory.h"
#include "mute_converter.h"
#include "mix_converter.h"
#include "volume_converter.h"

converter_factory::converter_factory() {
    converter_creators["mute"] = []() -> std::unique_ptr<audio_converter> {
        return std::make_unique<mute_converter>();
    };

    converter_creators["mix"] = []() -> std::unique_ptr<audio_converter> {
        return std::make_unique<mix_converter>();
    };

    converter_creators["volume"] = []() -> std::unique_ptr<audio_converter> {
        return std::make_unique<volume_converter>();
    };
}

std::unique_ptr<audio_converter> converter_factory::create_converter(const std::string& name) const {
    auto it = converter_creators.find(name);
    if (it == converter_creators.end()) {
        return nullptr;
    }

    return it->second();
}

std::string converter_factory::get_help() const {
    std::string help = "Available commands:\n";

    mute_converter mute;
    mix_converter mix;
    volume_converter volume;

    help += "mute - " + mute.get_description() + "\n";
    help += "  Usage: " + mute.get_usage() + "\n\n";

    help += "mix - " + mix.get_description() + "\n";
    help += "  Usage: " + mix.get_usage() + "\n\n";

    help += "volume - " + volume.get_description() + "\n";
    help += "  Usage: " + volume.get_usage() + "\n";

    return help;
}

bool converter_factory::has_converter(const std::string& name) const {
    return converter_creators.find(name) != converter_creators.end();
}