#pragma once

#include "Constants.hpp"
#include "TextureManager.hpp"
#include "Board.hpp"
#include "UIControls.hpp"

#include <stdexcept>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <chrono>

#include <SFML/Graphics.hpp>

class Game {
public:
    Game();
    void runGame();
    std::string getName();

private:
    void loadTextures();
    void setGameData(const char* file);
    void setWindowDimensions();
    void setFont(const char* file);

    void setTextCenter(sf::Text& text, float x, float y);
    void storeName(std::string& name);

    bool runWelcomeScreen();
    void runGameScreen();
    void runLeaderboardScreen();
    std::string configureLeaderboardTxt();

    bool isPaused();
    bool isGameOver();

    void resetGameData();

    TextureManager textMgr_;
    sf::RenderWindow window_;
    sf::RenderWindow leaderboard_;
    sf::Font font_;
    std::string playerName_;

    int width_;
    int height_;
    int leaderboardWidth_;
    int leaderboardHeight_;
    int numRows_;
    int numCols_;
    int numMines_;
    int numMinesRemaining_;
    long long totalElapsedTime_ = 0;

    bool pausedByButton_ = false;
    bool pausedByLeaderboard_ = false;
    bool isEndGame = false;
    bool isDebugMode_ = false;
    bool gameWon_ = false;
    bool gameLost_ = false;

    std::chrono::steady_clock::time_point startTime_;
    std::chrono::seconds accumulatedTime_;
};