#ifndef ui_renderer_h
#define ui_renderer_h

#include <SFML/Graphics.hpp>

class ui_renderer {
public:
    ui_renderer();
    void init();
    void set_stats(int gifts, int life_half);
    void draw(sf::RenderWindow& window);

private:
    sf::Text lives_text;
    sf::Text gift_text;
    sf::Sprite heart_sprite;
    sf::Font font;

    int gifts = 0;
    int life_half = 6;
    bool heart_texture_loaded = false;

    void draw_hearts(sf::RenderWindow& window);
};

#endif