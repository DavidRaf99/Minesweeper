#include "Board.hpp"

// Public
Board::Board(int rows, int cols, int mines, TextureManager &textMgr) : rows_(rows), cols_(cols),
    mines_(mines), textMgr_(textMgr), grid_(rows, std::vector<Tile>(cols)) {
    initializeBoard();
}

void Board::drawTileAndOverlays(sf::RenderWindow& window, bool isDebugMode) {
    for (std::vector<Tile>& row : grid_) {
        for (Tile& curTile : row) {
            window.draw(curTile.getSprite());

            const std::vector<sf::Sprite>& overlays = curTile.getOverlays();
            if (curTile.isFlagged()) {
                // First index of overlays is always the flag sprite
                window.draw(overlays[0]);
            }
            if (isDebugMode && curTile.isMine()) {
                window.draw(overlays[1]);
            }
            else if (curTile.isRevealed() && (curTile.isMine() || (curTile.getAdjacentMines() > 0))) {
                // Second index of overlays is always the mine or number sprite (YOU CANNOT HAVE BOTH)
                window.draw(overlays[1]);
            }
        }
    }
}

void Board::drawRevealedTiles(sf::RenderWindow& window) {
    for (std::vector<Tile>& row : grid_) {
        for (Tile& curTile : row) {
            sf::Sprite duplicate = curTile.getSprite();
            duplicate.setTexture(textMgr_.get("revealed"));

            window.draw(duplicate);
        }
    }
}

void Board::drawRevealedMines(sf::RenderWindow &window) {
    for (std::vector<Tile>& row : grid_) {
        for (Tile& curTile : row) {
            if (curTile.isMine()) {
                curTile.setRevealed(true);
                curTile.setSpriteTexture(textMgr_.get("revealed"));
                window.draw(curTile.getSprite());

                const std::vector<sf::Sprite>& overlays = curTile.getOverlays();
                window.draw(overlays[1]);
            }
        }
    }
}


void Board::resetBoard() {
    grid_ = std::vector<std::vector<Tile>>(rows_, std::vector<Tile>(cols_));
    initializeBoard();
}

Tile& Board::getTile(int r, int c) {
    return grid_[r][c];
}

void Board::revealTile(int r, int c) {
    Tile& tile = grid_[r][c];

    tile.revealTile();

    for (std::vector<Tile>& row : grid_) {
        for (Tile& curTile : row) {
            if (curTile.isRevealed()) {
                curTile.setSpriteTexture(textMgr_.get("revealed"));
            }
        }
    }
}

bool Board::checkWinCondition(int numRemainingMines) {

    if (numRemainingMines != 0) {
        return false;
    }

    for (std::vector<Tile>& row : grid_) {
        for (Tile& curTile : row) {
            if (curTile.isMine()) {
                if (!curTile.isFlagged() || curTile.isRevealed()) {
                    return false;
                }
            }
            else {
                if (!curTile.isRevealed()) {
                    return false;
                }
            }
        }
    }

    return true;
}

bool Board::checkLoseCondition() {
    for (std::vector<Tile>& row : grid_) {
        for (Tile& curTile : row) {
            if (curTile.isMine() && curTile.isRevealed()) {
                return true;
            }
        }
    }

    return false;
}

// Private
void Board::initializeBoard() {
    generateMines();
    linkNeighbors();
    mineAdjacency();
    setTileSprites();
}

void Board::setTileSprites() {
    for (size_t r = 0; r < rows_; ++r) {
        for (size_t c = 0; c < cols_; ++c) {
            Tile& tile = grid_[r][c];
            tile.setSpritePosition(c * TILE_SIZE, r * TILE_SIZE);
            tile.setSpriteTexture(textMgr_.get("hidden"));

            tile.addOverlay(c * TILE_SIZE, r * TILE_SIZE, textMgr_.get("flag"));
            if (tile.isMine()) {
                tile.addOverlay(c * TILE_SIZE, r * TILE_SIZE, textMgr_.get("mine"));
            }
            else if (tile.getAdjacentMines() > 0) {
                std::string adjstr = std::to_string(tile.getAdjacentMines());
                tile.addOverlay(c * TILE_SIZE, r * TILE_SIZE, textMgr_.get("num" + adjstr));
            }
        }
    }
}

void Board::generateMines() {
    std::vector<std::pair<int, int>> positions;
    for (size_t r = 0; r < rows_; ++r) {
        for (size_t c = 0; c < cols_; ++c) {
            positions.emplace_back(r, c);
        }
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(positions.begin(), positions.end(), gen);

    for (size_t i = 0; i < mines_; ++i) {
        size_t row = positions[i].first;
        size_t col = positions[i].second;
        grid_[row][col].setMine(true);
    }
}

void Board::linkNeighbors() {
    for (size_t r = 0; r < rows_; ++r) {
        for (size_t c = 0; c < cols_; ++c) {

            Tile& curTile = grid_[r][c];

            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {

                    if (dr == 0 && dc == 0) {
                        continue;
                    }
                    if (r + dr >= 0 && r + dr < rows_ && c + dc >= 0 && c + dc < cols_) {
                        curTile.addNeighbor(&grid_[r+dr][c+dc]);
                    }

                }
            }

        }
    }
}

void Board::mineAdjacency() {
    for (std::vector<Tile>& row : grid_) {
        for (Tile& curTile : row) {

            int numAdjacent = 0;
            const std::vector<Tile*>& neighbors = curTile.getNeighbors();

            for (Tile* neighbor : neighbors) {
                if (neighbor->isMine()) {
                    numAdjacent++;
                }
            }

            curTile.setAdjacentMines(numAdjacent);
        }
    }
}
