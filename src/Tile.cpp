#include "Tile.hpp"

Tile::Tile() : revealed_(false), mine_(false), flagged_(false), adjacentMines_(0) {}

void Tile::setRevealed(bool revealed) {
    revealed_ = revealed;
}
bool Tile::isRevealed() const {
    return revealed_;
}

void Tile::setMine(bool mine) {
    mine_ = mine;
}
bool Tile::isMine() const {
    return mine_;
}

void Tile::setFlagged(bool flagged) {
    flagged_ = flagged;
}
bool Tile::isFlagged() const {
    return flagged_;
}

void Tile::setAdjacentMines(int count) {
    adjacentMines_ = count;
}
int Tile::getAdjacentMines() const {
    return adjacentMines_;
}

void Tile::setSpritePosition(float x, float y) {
    baseSprite_.setPosition(x, y);
}
void Tile::setSpriteTexture(const sf::Texture& texture) {
    baseSprite_.setTexture(texture);
}
const sf::Sprite& Tile::getSprite() const {
    return baseSprite_;
}

void Tile::addNeighbor(Tile* neighbor) {
    neighbors_.push_back(neighbor);
}
const std::vector<Tile*>& Tile::getNeighbors() const {
    return neighbors_;
}

void Tile::addOverlay(int x, int y, const sf::Texture& texture) {
    sf::Sprite overlay;
    overlay.setTexture(texture);
    overlay.setPosition(x, y);
    overlays_.push_back(overlay);
}
const std::vector<sf::Sprite>& Tile::getOverlays() const {
    return overlays_;
}

void Tile::revealTile() {
    if (revealed_) return;

    revealed_ = true;

    if (adjacentMines_ == 0 && !mine_) {
        for (size_t i = 0; i < neighbors_.size(); ++i) {
            neighbors_[i]->revealTile();
        }
    }
}










