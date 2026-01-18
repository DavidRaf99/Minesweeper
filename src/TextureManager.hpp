#pragma once

#include <unordered_map>
#include <string>
#include <stdexcept>

#include <SFML/Graphics.hpp>

class TextureManager {
public:
    void load(const std::string& key, const std::string& path);
    const sf::Texture& get(const std::string& key) const;

private:
    std::unordered_map<std::string, sf::Texture> textures_;
};