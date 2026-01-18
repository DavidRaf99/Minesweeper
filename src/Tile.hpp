#pragma once

#include "Constants.hpp"

#include <vector>

#include <SFML/Graphics.hpp>

class Tile {
public:
    Tile();

    void setRevealed(bool revealed);
    bool isRevealed() const;

    void setMine(bool mine);
    bool isMine() const;

    void setFlagged(bool flagged);
    bool isFlagged() const;

    void setAdjacentMines(int count);
    int getAdjacentMines() const;

    void setSpritePosition(float x, float y);
    void setSpriteTexture(const sf::Texture& texture);
    const sf::Sprite& getSprite() const;

    void addNeighbor(Tile* neighbor);
    const std::vector<Tile*>& getNeighbors() const;

    void addOverlay(int x, int y, const sf::Texture& texture);
    const std::vector<sf::Sprite>& getOverlays() const;

    void revealTile();

private:
    bool revealed_;
    bool mine_;
    bool flagged_;
    int adjacentMines_;
    std::vector<Tile*> neighbors_;
    sf::Sprite baseSprite_;
    std::vector<sf::Sprite> overlays_;
};