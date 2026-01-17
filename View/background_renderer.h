#ifndef background_renderer_h
#define background_renderer_h

#include <SFML/Graphics.hpp>

class background_renderer {
public:
    background_renderer();
    void init();
    void set_camera_y(float camera_y);
    void draw(sf::RenderWindow& window);

private:
    sf::Sprite background_sprite;
    sf::Texture background_texture;
    float camera_y = 300.f;
    bool texture_loaded = false;
};

#endif