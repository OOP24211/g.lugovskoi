#ifndef game_object_h
#define game_object_h

#include <SFML/Graphics.hpp>

class game_object {
public:
    virtual ~game_object() = default;

    virtual void update(float frame_time) = 0;
    virtual void draw(sf::RenderWindow& window) const = 0;
    virtual sf::FloatRect get_bounds() const = 0;
    virtual sf::Vector2f get_position() const = 0;

    bool is_active() const { return active; }
    void set_active(bool value) { active = value; }

protected:
    bool active = true;
};

#endif