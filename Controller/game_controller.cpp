#include "game_controller.h"
#include "../View/texture_manager.h"

void game_controller::load_all_textures() {
    auto& tm = texture_manager::get_instance();

    tm.load_texture("santa", "Resources/santa.png");
    tm.load_texture("tree", "Resources/tree.png");
    tm.load_texture("snowdrift", "Resources/snowdrift.png");
    tm.load_texture("gift", "Resources/gift.png");
    tm.load_texture("heart", "Resources/heart.png");
    tm.load_texture("background", "Resources/background.png");
}

game_controller::game_controller() {
    load_all_textures();
    santa.init_texture();
    background.init();
    ui.init();
    world.init();
}

void game_controller::update(float frame_time) {
    if (!game_over && !game_win) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            santa.move_left(frame_time);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            santa.move_right(frame_time);
        }
        santa.move_down(frame_time);

        santa.update(frame_time);
        world.update(frame_time, santa, gift_count, life_half, game_over, game_win);

        update_camera();
        generate_new_objects();
        cleanup_old_objects();

        ui.set_stats(gift_count, life_half);
    } else {
        check_game_end(frame_time);
    }
}

void game_controller::render(sf::RenderWindow& window) {
    window.setView(cam.get_view());

    background.set_camera_y(cam.get_y());
    background.draw(window);

    world.draw(window);
    santa.draw(window);

    window.setView(window.getDefaultView());
    ui.draw(window);

    if (game_over || game_win) {
        std::string message = game_win ? "You Win!\n20 gifts collected!" : "Game Over!";
        game_over_renderer.set_message(message, show_exit_message);
        game_over_renderer.draw(window);
    }
}

void game_controller::update_camera() {
    cam.update(santa.get_position().y);
}

void game_controller::generate_new_objects() {
    const float generation_ahead = 1000.f;
    float last_y = world.get_last_object_y();

    if (santa.get_position().y > last_y - generation_ahead) {
        world.generate_objects(santa.get_position().y);
    }
}

void game_controller::cleanup_old_objects() {
    float camera_top = cam.get_y() - 300.f;
    world.cleanup_objects(camera_top);
}

void game_controller::check_game_end(float frame_time) {
    if (game_end_timer < game_end_delay) {
        game_end_timer += frame_time;
        if (game_end_timer >= game_end_delay) {
            show_exit_message = true;
        }
    }
}