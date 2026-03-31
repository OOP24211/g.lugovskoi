#include "camera.h"

camera::camera() {
    view = sf::View(sf::FloatRect(0, 0, 800, 600));
    view.setCenter(400.f, 300.f);
}

void camera::update(float santa_y) {
    if (santa_y > camera_y - 150.f) {
        camera_y = santa_y + 150.f;
    }
    view.setCenter(400.f, camera_y);
}

sf::View& camera::get_view() {
    return view;
}