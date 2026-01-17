#include "game_over_renderer.h"

game_over_renderer::game_over_renderer() {
    font.loadFromFile("Resources/arial.ttf");

    message_text.setFont(font);
    message_text.setCharacterSize(50);
    message_text.setFillColor(sf::Color::Yellow);

    exit_text.setFont(font);
    exit_text.setCharacterSize(20);
    exit_text.setFillColor(sf::Color::White);
    exit_text.setString("Press key to exit");
}

void game_over_renderer::set_message(const std::string& message, bool show_exit) {
    this->message = message;
    this->show_exit = show_exit;
}

void game_over_renderer::draw(sf::RenderWindow& window) {
    message_text.setString(message);

    sf::FloatRect msg_bounds = message_text.getLocalBounds();
    message_text.setOrigin(msg_bounds.width / 2, msg_bounds.height / 2);
    message_text.setPosition(400.f, 300.f);
    window.draw(message_text);

    if (show_exit) {
        sf::FloatRect exit_bounds = exit_text.getLocalBounds();
        exit_text.setOrigin(exit_bounds.width / 2, exit_bounds.height / 2);
        exit_text.setPosition(400.f, 400.f);
        window.draw(exit_text);
    }
}