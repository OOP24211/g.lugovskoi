#ifndef texture_manager_h
#define texture_manager_h

#include <SFML/Graphics.hpp>
#include <memory>
#include <unordered_map>
#include <string>
#include <stdexcept>

class texture_manager {
public:
    static texture_manager& get_instance();

    texture_manager(const texture_manager&) = delete;
    texture_manager& operator=(const texture_manager&) = delete;

    bool load_texture(const std::string& name, const std::string& filename);
    sf::Texture& get_texture(const std::string& name);

private:
    texture_manager() = default;
    ~texture_manager() = default;

    std::unordered_map<std::string, std::unique_ptr<sf::Texture>> textures;
};

#endif