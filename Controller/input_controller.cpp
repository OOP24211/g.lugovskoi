#include "input_controller.h"

bool input_controller::is_left_pressed() const {
    return sf::Keyboard::isKeyPressed(sf::Keyboard::Left);
}

bool input_controller::is_right_pressed() const {
    return sf::Keyboard::isKeyPressed(sf::Keyboard::Right);
}