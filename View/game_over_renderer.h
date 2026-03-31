#ifndef game_over_renderer_h
#define game_over_renderer_h

#include <SFML/Graphics.hpp>
#include <string>

class game_over_renderer {
public:
    game_over_renderer();
    void set_message(const std::string& message, bool show_exit);
    void draw(sf::RenderWindow& window);

private:
    sf::Text message_text;
    sf::Text exit_text;
    sf::Font font;

    std::string message;
    bool show_exit = false;
};

#endif