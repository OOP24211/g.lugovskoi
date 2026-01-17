#ifndef santa_h
#define santa_h

#include "game_object.h"

class santa : public game_object {
public:
    santa();

    void init_texture();

    void update(float frame_time) override;
    void draw(sf::RenderWindow& window) const override;
    sf::FloatRect get_bounds() const override;
    sf::Vector2f get_position() const override;

    void trigger_blink(float duration);
    void move_left(float frame_time);
    void move_right(float frame_time);
    void move_down(float frame_time);

private:
    sf::Sprite sprite;
    float blink_time_left = 0.0f;
    float blink_timer = 0.0f;
    bool blink_visible = true;
    bool texture_initialized = false;
};

#endif