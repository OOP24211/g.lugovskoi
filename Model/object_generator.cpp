#include "object_generator.h"

object_generator::object_generator() :
        rng(std::random_device{}()),
        lane_dist(0, 4),
        distance_dist(80, 160),
        type_dist(0, 99) {}

game_object_factory::type object_generator::get_random_type() {
    int random_type = type_dist(rng);
    if (random_type < 30) {
        return game_object_factory::type::gift;
    } else if (random_type < 65) {
        return game_object_factory::type::tree;
    } else {
        return game_object_factory::type::snowdrift;
    }
}

void object_generator::generate_objects(float player_y, std::vector<std::unique_ptr<game_object>>& objects, float& last_object_y) {
    const float generation_ahead = 1000.f;

    if (player_y > last_object_y - generation_ahead) {
        for (int i = 0; i < 10; ++i) {
            int lane_index = lane_dist(rng);
            float pos_x = lane_x[lane_index] - 32.f;

            last_object_y += distance_dist(rng);
            auto new_object = game_object_factory::create(get_random_type(), pos_x, last_object_y);
            objects.push_back(std::move(new_object));
        }
    }
}

void object_generator::cleanup_objects(float camera_top, std::vector<std::unique_ptr<game_object>>& objects) {
    objects.erase(
            std::remove_if(objects.begin(), objects.end(),
                           [camera_top](const std::unique_ptr<game_object>& obj) {
                               return obj->get_position().y < camera_top - 200.f;
                           }),
            objects.end()
    );
}