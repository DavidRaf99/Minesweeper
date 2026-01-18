#pragma once

#include "Constants.hpp"
#include "TextureManager.hpp"

#include <SFML/Graphics.hpp>

class UIControls {
public:
    UIControls(int rows, int cols, TextureManager& textMgr);
    void draw(sf::RenderWindow& window);

    sf::Sprite& getFaceButton();
    sf::Sprite& getDebugButton();
    sf::Sprite& getPausePlayButton();
    sf::Sprite& getLeaderboardButton();

    void updateFaceButton(bool gameWon, bool gameLost);
    void updatePausePlayButton(bool isPaused);


private:
    int rows_;
    int cols_;
    TextureManager& textMgr_;
    sf::Sprite faceButton_;
    sf::Sprite debugButton_;
    sf::Sprite pauseplayButton_;
    sf::Sprite leaderboardButton_;
};