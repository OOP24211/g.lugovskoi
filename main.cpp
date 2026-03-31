#include <SFML/Graphics.hpp>
#include "Controller/game_controller.h"

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Santa Game");
    window.setFramerateLimit(60);

    game_controller game;
    sf::Clock clock;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if ((game.is_game_over() || game.is_game_win()) && event.type == sf::Event::KeyPressed) {
                window.close();
            }
        }

        if (game.should_exit()) {
            window.close();
            continue;
        }

        game.update(dt);
        window.clear();
        game.render(window);
        window.display();
    }

    return 0;
}