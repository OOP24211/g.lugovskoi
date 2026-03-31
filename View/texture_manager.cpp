#include "texture_manager.h"

texture_manager& texture_manager::get_instance() {
    static texture_manager instance;
    return instance;
}

bool texture_manager::load_texture(const std::string& name, const std::string& filename) {
    auto texture = std::make_unique<sf::Texture>();
    if (texture->loadFromFile(filename)) {
        textures[name] = std::move(texture);
        return true;
    }
    return false;
}

sf::Texture& texture_manager::get_texture(const std::string& name) {
    auto it = textures.find(name);
    if (it != textures.end()) {
        return *(it->second);
    }
    throw std::runtime_error("Texture not found: " + name);
}