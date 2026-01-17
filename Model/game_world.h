#ifndef game_world_h
#define game_world_h

#include "game_object.h"
#include "santa.h"
#include <vector>
#include <memory>
#include <random>

enum class object_type { tree, snowdrift, gift };

struct spawned_object {
    object_type type;
    std::unique_ptr<game_object> object;
};

class game_world {
public:
    game_world();

    void init();
    void update(float frame_time, santa& santa, int& gifts, int& life_half, bool& game_over, bool& game_win);
    void draw(sf::RenderWindow& window) const;

    void generate_objects(float player_y);
    void cleanup_objects(float camera_top);

    float get_last_object_y() const { return last_object_y; }

private:
    std::vector<spawned_object> objects;
    float last_object_y = -200.f;

    const float lane_x[5] = {80.f, 240.f, 400.f, 560.f, 720.f};

    std::mt19937 rng;
    std::uniform_int_distribution<int> lane_dist;
    std::uniform_int_distribution<int> distance_dist;
    std::uniform_int_distribution<int> type_dist;

    void check_collisions(santa& santa, int& gifts, int& life_half, bool& game_over, bool& game_win);
    std::unique_ptr<game_object> create_object(object_type type, float pos_x, float pos_y);
};

#endif