#include "santa.h"
#include "../View/texture_manager.h"

santa::santa() {
    sprite.setPosition(400.f - 32.f, 0.f);
}

void santa::init_texture() {
    auto& tm = texture_manager::get_instance();
    sprite.setTexture(tm.get_texture("santa"));

    auto texture_size = sprite.getTexture()->getSize();
    sprite.setScale(64.f / texture_size.x, 64.f / texture_size.y);
    texture_initialized = true;
}

void santa::update(float frame_time) {
    if (blink_time_left > 0.0f) {
        blink_time_left -= frame_time;
        blink_timer += frame_time;

        const float blink_interval = 0.1f;
        if (blink_timer >= blink_interval) {
            blink_timer = 0.0f;
            blink_visible = !blink_visible;
        }

        if (blink_time_left <= 0.0f) {
            blink_time_left = 0.0f;
            blink_visible = true;
        }
    }
}

void santa::draw(sf::RenderWindow& window) const {
    if ((blink_time_left <= 0.0f || blink_visible) && texture_initialized) {
        window.draw(sprite);
    }
}

sf::FloatRect santa::get_bounds() const {
    if (texture_initialized) {
        return sprite.getGlobalBounds();
    }
    return sf::FloatRect(sprite.getPosition().x, sprite.getPosition().y, 64.f, 64.f);
}

sf::Vector2f santa::get_position() const {
    return sprite.getPosition();
}

void santa::trigger_blink(float duration) {
    blink_time_left = duration;
    blink_timer = 0.0f;
    blink_visible = false;
}

void santa::move_left(float frame_time) {
    float new_pos_x = sprite.getPosition().x - 300.f * frame_time;
    if (new_pos_x < 0.f) new_pos_x = 0.f;
    sprite.setPosition(new_pos_x, sprite.getPosition().y);
}

void santa::move_right(float frame_time) {
    float new_pos_x = sprite.getPosition().x + 300.f * frame_time;
    if (new_pos_x > 800.f - 64.f) new_pos_x = 800.f - 64.f;
    sprite.setPosition(new_pos_x, sprite.getPosition().y);
}

void santa::move_down(float frame_time) {
    sprite.move(0.f, 150.f * frame_time);
}