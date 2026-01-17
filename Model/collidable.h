#ifndef collidable_h
#define collidable_h

#include <SFML/Graphics.hpp>

class collidable {
public:
    virtual sf::FloatRect get_bounds() const = 0;
    virtual void on_collision() = 0;
    virtual ~collidable() = default;
};

#endif