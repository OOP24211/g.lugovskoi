#ifndef sprite_loader_h
#define sprite_loader_h

#include <SFML/Graphics.hpp>
#include <string>

class sprite_loader {
public:
    static void load_sprite(sf::Sprite& sprite, const std::string& texture_name);
    static void scale_to_size(sf::Sprite& sprite, float target_width, float target_height);
};

#endif