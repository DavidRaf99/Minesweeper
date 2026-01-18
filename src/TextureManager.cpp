#include "TextureManager.hpp"

void TextureManager::load(const std::string& key, const std::string& path) {
    sf::Texture texture;
    if (!texture.loadFromFile(path)) {
        throw std::runtime_error("Failed to load texture: " + path);
    }
    textures_[key] = texture;
}

const sf::Texture& TextureManager::get(const std::string& key) const {
    return textures_.at(key);
}
