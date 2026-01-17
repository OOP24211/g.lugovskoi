#ifndef game_controller_h
#define game_controller_h

#include "../Model/santa.h"
#include "../Model/game_world.h"
#include "../View/camera.h"
#include "../View/ui_renderer.h"
#include "../View/background_renderer.h"
#include "../View/game_over_renderer.h"

class game_controller {
public:
    game_controller();

    void update(float frame_time);
    void render(sf::RenderWindow& window);

    bool is_game_over() const { return game_over; }
    bool is_game_win() const { return game_win; }
    bool should_exit() const { return exit_confirmed; }

private:
    santa santa;
    game_world world;
    camera cam;
    ui_renderer ui;
    background_renderer background;
    game_over_renderer game_over_renderer;

    int gift_count = 0;
    int life_half = 6;
    bool game_over = false;
    bool game_win = false;
    bool exit_confirmed = false;

    float game_end_timer = 0.f;
    const float game_end_delay = 3.0f;
    bool show_exit_message = false;

    void update_camera();
    void generate_new_objects();
    void cleanup_old_objects();
    void check_game_end(float frame_time);
    void load_all_textures();
};

#endif