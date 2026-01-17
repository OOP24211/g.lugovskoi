#include "game_world.h"
#include "../View/texture_manager.h"
#include <algorithm>

game_world::game_world() :
        rng(std::random_device{}()),
        lane_dist(0, 4),
        distance_dist(80, 160),
        type_dist(0, 99) {
}

void game_world::init() {
    for (int i = 0; i < 20; ++i) {
        int lane_index = lane_dist(rng);
        float pos_x = lane_x[lane_index];

        int random_type = type_dist(rng);
        object_type type;

        if (random_type < 30) {
            type = object_type::gift;
        } else if (random_type < 65) {
            type = object_type::tree;
        } else {
            type = object_type::snowdrift;
        }

        last_object_y += distance_dist(rng);
        auto new_object = create_object(type, pos_x - 32.f, last_object_y);
        objects.push_back({type, std::move(new_object)});
    }
}

void game_world::update(float frame_time, santa& santa, int& gifts, int& life_half, bool& game_over, bool& game_win) {
    for (auto& obj : objects) {
        if (obj.object->is_active()) {
            obj.object->update(frame_time);
        }
    }

    check_collisions(santa, gifts, life_half, game_over, game_win);
}

void game_world::draw(sf::RenderWindow& window) const {
    for (const auto& obj : objects) {
        if (obj.object->is_active()) {
            obj.object->draw(window);
        }
    }
}

void game_world::generate_objects(float player_y) {
    const float generation_ahead = 1000.f;

    if (player_y > last_object_y - generation_ahead) {
        for (int i = 0; i < 10; ++i) {
            int lane_index = lane_dist(rng);
            float pos_x = lane_x[lane_index];

            int random_type = type_dist(rng);
            object_type type;

            if (random_type < 30) {
                type = object_type::gift;
            } else if (random_type < 65) {
                type = object_type::tree;
            } else {
                type = object_type::snowdrift;
            }

            last_object_y += distance_dist(rng);
            auto new_object = create_object(type, pos_x - 32.f, last_object_y);
            objects.push_back({type, std::move(new_object)});
        }
    }
}

void game_world::cleanup_objects(float camera_top) {
    objects.erase(
            std::remove_if(objects.begin(), objects.end(),
                           [camera_top](const spawned_object& obj) {
                               return obj.object->get_position().y < camera_top - 200.f;
                           }),
            objects.end()
    );
}

void game_world::check_collisions(santa& santa, int& gifts, int& life_half, bool& game_over, bool& game_win) {
    for (auto& obj : objects) {
        if (!obj.object->is_active()) continue;
        if (!santa.get_bounds().intersects(obj.object->get_bounds())) continue;

        if (obj.type == object_type::gift) {
            gifts++;
            obj.object->set_active(false);

            if (gifts >= 20) {
                game_win = true;
            }
            continue;
        }

        if (obj.type == object_type::tree) {
            life_half -= 2;
            santa.trigger_blink(0.8f);
        } else if (obj.type == object_type::snowdrift) {
            life_half -= 1;
            santa.trigger_blink(0.6f);
        }

        obj.object->set_active(false);

        if (life_half <= 0) {
            life_half = 0;
            game_over = true;
        }
    }
}

std::unique_ptr<game_object> game_world::create_object(object_type type, float pos_x, float pos_y) {
    class concrete_object : public game_object {
    private:
        sf::Sprite sprite;

    public:
        concrete_object(const std::string& tex_name, float pos_x, float pos_y) {
            auto& tm = texture_manager::get_instance();
            sprite.setTexture(tm.get_texture(tex_name));

            auto texture_size = sprite.getTexture()->getSize();
            sprite.setScale(64.f / texture_size.x, 64.f / texture_size.y);
            sprite.setPosition(pos_x, pos_y);
        }

        void update(float frame_time) override {
            (void)frame_time;
        }

        void draw(sf::RenderWindow& window) const override {
            window.draw(sprite);
        }

        sf::FloatRect get_bounds() const override {
            return sprite.getGlobalBounds();
        }

        sf::Vector2f get_position() const override {
            return sprite.getPosition();
        }
    };

    switch (type) {
        case object_type::tree:
            return std::make_unique<concrete_object>("tree", pos_x, pos_y);
        case object_type::snowdrift:
            return std::make_unique<concrete_object>("snowdrift", pos_x, pos_y);
        case object_type::gift:
            return std::make_unique<concrete_object>("gift", pos_x, pos_y);
        default:
            return nullptr;
    }
}