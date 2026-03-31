#include "ui_renderer.h"
#include "texture_manager.h"

ui_renderer::ui_renderer() {
    font.loadFromFile("Resources/arial.ttf");

    lives_text.setFont(font);
    lives_text.setCharacterSize(20);
    lives_text.setFillColor(sf::Color::White);
    lives_text.setPosition(10.f, 10.f);

    gift_text.setFont(font);
    gift_text.setCharacterSize(20);
    gift_text.setFillColor(sf::Color::White);
    gift_text.setPosition(650.f, 10.f);
}

void ui_renderer::init() {
    auto& tm = texture_manager::get_instance();
    heart_sprite.setTexture(tm.get_texture("heart"));
    auto texture_size = heart_sprite.getTexture()->getSize();
    heart_sprite.setScale(32.f / texture_size.x, 32.f / texture_size.y);
    heart_texture_loaded = true;
}

void ui_renderer::set_stats(int gifts, int life_half) {
    this->gifts = gifts;
    this->life_half = life_half;

    int full_hearts = life_half / 2;
    bool half_heart = (life_half % 2 == 1);
    lives_text.setString("Lives: " + std::to_string(full_hearts) + (half_heart ? ".5" : ""));
    gift_text.setString("Gifts: " + std::to_string(gifts));
}

void ui_renderer::draw(sf::RenderWindow& window) {
    window.draw(lives_text);
    window.draw(gift_text);
    draw_hearts(window);
}

void ui_renderer::draw_hearts(sf::RenderWindow& window) {
    if (!heart_texture_loaded) return;

    int full_hearts = life_half / 2;
    bool half_heart = (life_half % 2 == 1);

    for (int i = 0; i < full_hearts; ++i) {
        heart_sprite.setPosition(10.f + i * 40.f, 50.f);
        window.draw(heart_sprite);
    }

    if (half_heart) {
        heart_sprite.setPosition(10.f + full_hearts * 40.f, 50.f);
        heart_sprite.setColor(sf::Color(255, 255, 255, 128));
        window.draw(heart_sprite);
        heart_sprite.setColor(sf::Color::White);
    }
}