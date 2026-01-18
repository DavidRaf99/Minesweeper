#pragma once

#include "Constants.hpp"
#include "TextureManager.hpp"
#include "Tile.hpp"

#include <vector>
#include <random>
#include <algorithm>
#include <utility>

#include <SFML/Graphics.hpp>

class Board {
public:
    Board(int rows, int cols, int mines, TextureManager& textMgr);
    void drawTileAndOverlays(sf::RenderWindow& window, bool isDebugMode);
    void drawRevealedTiles(sf::RenderWindow& window);
    void drawRevealedMines(sf::RenderWindow& window);
    void resetBoard();

    Tile& getTile(int r, int c);
    void revealTile(int r, int c);

    bool checkWinCondition(int numRemainingMines);
    bool checkLoseCondition();

private:
    void initializeBoard();
    void setTileSprites();
    void generateMines();
    void linkNeighbors();
    void mineAdjacency();

    int rows_;
    int cols_;
    int mines_;
    TextureManager& textMgr_;
    std::vector<std::vector<Tile>> grid_;
};