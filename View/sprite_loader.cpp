#include "sprite_loader.h"
#include "texture_manager.h"
#include <iostream>

void sprite_loader::load_sprite(sf::Sprite& sprite, const std::string& texture_name) {
    try {
        auto& tm = texture_manager::get_instance();
        sprite.setTexture(tm.get_texture(texture_name));
    } catch (const std::exception& e) {
        std::cerr << "Error in sprite_loader::load_sprite: " << e.what() << std::endl;
    }
}

void sprite_loader::scale_to_size(sf::Sprite& sprite, float target_width, float target_height) {
    if (sprite.getTexture()) {
        auto texture_size = sprite.getTexture()->getSize();
        sprite.setScale(target_width / texture_size.x, target_height / texture_size.y);
    }
}