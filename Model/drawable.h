#ifndef drawable_h
#define drawable_h

#include <SFML/Graphics.hpp>

class drawable {
public:
    virtual void draw(sf::RenderWindow& window) = 0;
    virtual ~drawable() = default;
};

#endif