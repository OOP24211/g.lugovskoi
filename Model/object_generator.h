#ifndef object_generator_h
#define object_generator_h

#include "game_object_factory.h"
#include <vector>
#include <memory>
#include <random>

class object_generator {
public:
    object_generator();
    void generate_objects(float player_y, std::vector<std::unique_ptr<game_object>>& objects, float& last_object_y);
    void cleanup_objects(float camera_top, std::vector<std::unique_ptr<game_object>>& objects);

private:
    const float lane_x[5] = {80.f, 240.f, 400.f, 560.f, 720.f};

    std::mt19937 rng;
    std::uniform_int_distribution<int> lane_dist;
    std::uniform_int_distribution<int> distance_dist;
    std::uniform_int_distribution<int> type_dist;

    game_object_factory::type get_random_type();
};

#endif