#ifndef camera_h
#define camera_h

#include <SFML/Graphics.hpp>

class camera {
public:
    camera();
    void update(float santa_y);
    sf::View& get_view();
    float get_y() const { return camera_y; }

private:
    sf::View view;
    float camera_y = 300.f;
};

#endif