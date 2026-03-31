#include "background_renderer.h"

background_renderer::background_renderer() {
    texture_loaded = false;
}

void background_renderer::init() {
    if (background_texture.loadFromFile("Resources/background.png")) {
        background_sprite.setTexture(background_texture);
        texture_loaded = true;
    }
}

void background_renderer::set_camera_y(float camera_y) {
    this->camera_y = camera_y;
}

void background_renderer::draw(sf::RenderWindow& window) {
    if (!texture_loaded) return;

    auto tex_size = background_sprite.getTexture()->getSize();

    float bg_scale_x = 800.f / tex_size.x;
    float bg_scale_y = 600.f / tex_size.y;
    background_sprite.setScale(bg_scale_x, bg_scale_y);

    float scaled_height = tex_size.y * bg_scale_y;

    float start_y = camera_y - 300.f - (2 * scaled_height);

    for (int i = 0; i < 100; i++) {
        float bg_y = start_y + (i * scaled_height);
        background_sprite.setPosition(0, bg_y);
        window.draw(background_sprite);
    }
}