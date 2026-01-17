#ifndef input_controller_h
#define input_controller_h

#include <SFML/Window.hpp>

class input_controller {
public:
    bool is_left_pressed() const;
    bool is_right_pressed() const;
};

#endif