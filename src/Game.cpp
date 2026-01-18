#include "Game.hpp"

#include <chrono>

#include "DigitDisplay.hpp"

Game::Game() {
    loadTextures();
    setGameData("../files/config.cfg");
    setWindowDimensions();
    setFont("../files/font.ttf");
    window_.create(sf::VideoMode(width_, height_), "Minesweeper", sf::Style::Close);
}

// Setters
void Game::loadTextures() {
    textMgr_.load("mine", "../files/images/mine.png");
    textMgr_.load("hidden", "../files/images/tile_hidden.png");
    textMgr_.load("revealed", "../files/images/tile_revealed.png");
    textMgr_.load("flag", "../files/images/flag.png");
    textMgr_.load("num1", "../files/images/number_1.png");
    textMgr_.load("num2", "../files/images/number_2.png");
    textMgr_.load("num3", "../files/images/number_3.png");
    textMgr_.load("num4", "../files/images/number_4.png");
    textMgr_.load("num5", "../files/images/number_5.png");
    textMgr_.load("num6", "../files/images/number_6.png");
    textMgr_.load("num7", "../files/images/number_7.png");
    textMgr_.load("num8", "../files/images/number_8.png");
    textMgr_.load("happy", "../files/images/face_happy.png");
    textMgr_.load("win", "../files/images/face_win.png");
    textMgr_.load("lose", "../files/images/face_lose.png");
    textMgr_.load("digits", "../files/images/digits.png");
    textMgr_.load("debug", "../files/images/debug.png");
    textMgr_.load("pause", "../files/images/pause.png");
    textMgr_.load("play", "../files/images/play.png");
    textMgr_.load("leaderboard", "../files/images/leaderboard.png");
}
void Game::setGameData(const char* file) {
    std::ifstream gameFile(file);

    if (!gameFile) {
        throw std::runtime_error("Game data file could not be opened");
    }

    gameFile >> numCols_;
    gameFile >> numRows_;
    gameFile >> numMines_;

    if (gameFile.fail() || !gameFile.eof()) {
        throw std::runtime_error("Game data file was not configured properly");
    }

    gameFile.close();

    numMinesRemaining_ = numMines_;
}
void Game::setWindowDimensions() {
    width_ = numCols_ * 32;
    height_ = numRows_ * 32 + 100;
    leaderboardWidth_ = numCols_ * 16;
    leaderboardHeight_ = numRows_ * 16 + 50;
}
void Game::setFont(const char* file) {
    if (!font_.loadFromFile(file)) {
        throw std::runtime_error("Font file could not be opened");
    }
}
void Game::setTextCenter(sf::Text& text, float x, float y) {
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(textRect.left + textRect.width/2.0f, textRect.top + textRect.height/2.0f);
    text.setPosition(sf::Vector2f(x, y));
}
void Game::storeName(std::string& name) {
    name[0] = std::toupper(name[0]);
    for (size_t i = 1; i < name.size(); i++) {
        name[i] = std::tolower(name[i]);
    }

    playerName_ = name;
}

// Getters
std::string Game::getName() {
    return playerName_;
}

// Game Logic
void Game::runGame() {
    if (runWelcomeScreen()) {
        runGameScreen();
    }
}

bool Game::runWelcomeScreen() {
    // Welcome Text Settings
    sf::Text welcomeTxt("WELCOME TO MINESWEEPER!", font_, 24);
    welcomeTxt.setFillColor(sf::Color::White);
    welcomeTxt.setStyle(sf::Text::Bold | sf::Text::Underlined);
    setTextCenter(welcomeTxt, (width_/2.0f), (height_/2.0f - 150));

    // Enter Name Text Settings
    sf::Text nameTxt("Enter your name:", font_, 20);
    nameTxt.setFillColor(sf::Color::White);
    nameTxt.setStyle(sf::Text::Bold);
    setTextCenter(nameTxt, (width_/2.0f), (height_/2.0f - 75));

    // Player Name Text Settings
    std::string playerName = "";
    sf::Text inputTxt("", font_, 18);
    inputTxt.setFillColor(sf::Color::Yellow);
    inputTxt.setStyle(sf::Text::Bold);
    setTextCenter(inputTxt, (width_/2.0f), (height_/2.0f - 45));

    while (window_.isOpen()) {
        sf::Event event;

        while (window_.pollEvent(event)) {

            if (event.type == sf::Event::Closed) {
                window_.close();
                break;
            }

            else if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Enter) {
                    if (!playerName.empty()) {
                        window_.close();
                        storeName(playerName);
                        return true;
                    }
                }
                if (event.key.code == sf::Keyboard::Backspace) {
                    if (!playerName.empty()) {
                        playerName.pop_back();
                    }
                }
            }

            else if (event.type == sf::Event::TextEntered) {
                if (std::isalpha(static_cast<char>(event.text.unicode)) && playerName.size() < 10) {
                    playerName += static_cast<char>(event.text.unicode);
                }
            }
        }

        inputTxt.setString(playerName + "|");
        setTextCenter(inputTxt, (width_/2.0f), (height_/2.0f - 45));

        window_.clear(sf::Color::Blue);
        window_.draw(welcomeTxt);
        window_.draw(nameTxt);
        window_.draw(inputTxt);
        window_.display();
    }

    return false;
}

void Game::runGameScreen() {
    // Creates window, tiles, buttons, timer, and counter
    window_.create(sf::VideoMode(width_, height_), "Game Screen", sf::Style::Close);
    Board gameBoard(numRows_, numCols_, numMines_, textMgr_);
    UIControls uiButtons(numRows_, numCols_, textMgr_);
    DigitDisplay digitDisplays(numRows_, numCols_, numMines_, textMgr_.get("digits"));

    startTime_ = std::chrono::steady_clock::now();
    accumulatedTime_ = std::chrono::seconds(0);

    while (window_.isOpen()) {

        long long elapsedSeconds;

        if (isPaused() || isEndGame) {
            elapsedSeconds = accumulatedTime_.count();
        }
        else {
            auto nowTime = std::chrono::steady_clock::now();
            auto delta = nowTime - startTime_;
            elapsedSeconds = (accumulatedTime_ + std::chrono::duration_cast<std::chrono::seconds>(delta)).count();
        }

        int mins = elapsedSeconds / 60;
        int secs = elapsedSeconds % 60;

        digitDisplays.updateTimerSprites(mins, secs);

        sf::Event event;

        while (window_.pollEvent(event)) {

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                int mouseX = event.mouseButton.x;
                int mouseY = event.mouseButton.y;

                if (uiButtons.getFaceButton().getGlobalBounds().contains(mouseX, mouseY)) {
                    gameBoard.resetBoard();
                    digitDisplays.resetDigitDisplays();
                    resetGameData();
                }

                if (!isEndGame) {
                    int row = mouseY / TILE_SIZE;
                    int col = mouseX / TILE_SIZE;

                    if (!isPaused() && row >= 0 && row < numRows_ && col >= 0 && col < numCols_) {
                        gameBoard.revealTile(row, col);
                    }

                    if (!isPaused() && uiButtons.getDebugButton().getGlobalBounds().contains(mouseX, mouseY)) {
                        isDebugMode_ ? isDebugMode_ = false : isDebugMode_ = true;
                    }

                    if (uiButtons.getPausePlayButton().getGlobalBounds().contains(mouseX, mouseY)) {
                        if (!pausedByButton_) {
                            pausedByButton_ = true;
                            auto now = std::chrono::steady_clock::now();
                            accumulatedTime_ += std::chrono::duration_cast<std::chrono::seconds>(now - startTime_);
                        }
                        else {
                            startTime_ = std::chrono::steady_clock::now();
                            pausedByButton_ = false;
                        }
                    }

                    if (uiButtons.getLeaderboardButton().getGlobalBounds().contains(mouseX, mouseY)) {
                        if (!pausedByLeaderboard_) {

                            pausedByLeaderboard_ = true;
                            auto now = std::chrono::steady_clock::now();
                            accumulatedTime_ += std::chrono::duration_cast<std::chrono::seconds>(now - startTime_);

                            // Update game screen
                            gameBoard.drawRevealedTiles(window_);
                            uiButtons.updatePausePlayButton(isPaused());
                            uiButtons.draw(window_);
                            window_.display();

                            // Create leaderboard screen
                            runLeaderboardScreen();

                            // Update timer after closing leaderboard screen
                            startTime_ = std::chrono::steady_clock::now();
                            pausedByLeaderboard_ = false;
                        }
                    }
                }
            }

            if (!isEndGame && !isPaused() && event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Right) {
                int mouseX = event.mouseButton.x;
                int mouseY = event.mouseButton.y;

                int row = mouseY / TILE_SIZE;
                int col = mouseX / TILE_SIZE;

                if (row >= 0 && row < numRows_ && col >= 0 && col < numCols_) {
                    Tile& tile = gameBoard.getTile(row, col);
                    if (!tile.isFlagged()) {
                        tile.setFlagged(true);
                        digitDisplays.updateCounterSprites(--numMinesRemaining_);
                    }
                    else {
                        tile.setFlagged(false);
                        digitDisplays.updateCounterSprites(++numMinesRemaining_);
                    }
                }
            }

            if (event.type == sf::Event::Closed) {
                window_.close();
                return;
            }
        }

        gameWon_ = gameBoard.checkWinCondition(numMinesRemaining_);
        gameLost_ = gameBoard.checkLoseCondition();

        uiButtons.updateFaceButton(gameWon_, gameLost_);
        uiButtons.updatePausePlayButton(isPaused());

        window_.clear(sf::Color::White);
        if (isPaused()) {
            gameBoard.drawRevealedTiles(window_);
        }
        else {
            gameBoard.drawTileAndOverlays(window_, isDebugMode_);

            if (gameLost_) {
                gameBoard.drawRevealedMines(window_);
            }
        }
        uiButtons.draw(window_);
        digitDisplays.draw(window_);
        window_.display();

        // Handle the end of the game
        if ((gameLost_ || gameWon_) && !isEndGame) {
            auto now = std::chrono::steady_clock::now();
            accumulatedTime_ += std::chrono::duration_cast<std::chrono::seconds>(now - startTime_);
            totalElapsedTime_ = accumulatedTime_.count();
            isEndGame = true;

            if (gameWon_) {
                runLeaderboardScreen();
            }
        }
    }
}

void Game::runLeaderboardScreen() {
    // Run leaderboard screen while not interfering with game screen by voiding any input
    std::string lbContent =  configureLeaderboardTxt();

    leaderboard_.create(sf::VideoMode(leaderboardWidth_, leaderboardHeight_), "Leaderboard", sf::Style::Close);

    sf::Text leaderboardTxt("LEADERBOARD", font_, 20);
    leaderboardTxt.setFillColor(sf::Color::White);
    leaderboardTxt.setStyle(sf::Text::Bold | sf::Text::Underlined);
    setTextCenter(leaderboardTxt, (leaderboardWidth_/2.0f), (leaderboardHeight_/2.0f - 120));

    sf::Text contentTxt(lbContent, font_, 18);
    contentTxt.setFillColor(sf::Color::White);
    contentTxt.setStyle(sf::Text::Bold);
    setTextCenter(contentTxt, (leaderboardWidth_/2.0f), (leaderboardHeight_/2.0f + 20));

    while (leaderboard_.isOpen()) {
        sf::Event lbEvent;
        while (leaderboard_.pollEvent(lbEvent)) {
            if (lbEvent.type == sf::Event::Closed) {
                leaderboard_.close();
            }
        }

        sf::Event gameEvent;
        while (window_.pollEvent(gameEvent)) {
            if (gameEvent.type == sf::Event::Closed) {
                leaderboard_.close();
                window_.close();
                pausedByLeaderboard_ = false;
                return;
            }
            // Ignores all other input
        }

        leaderboard_.clear(sf::Color::Blue);
        leaderboard_.draw(leaderboardTxt);
        leaderboard_.draw(contentTxt);
        leaderboard_.display();
    }
}

std::string Game::configureLeaderboardTxt() {
    std::ifstream inLBFile("../files/leaderboard.txt");

    if (!inLBFile) {
        throw std::runtime_error("Leaderboard text file could not be opened");
    }

    std::vector<std::pair<int, std::string>> leaders;

    std::string singleLine;
    while (std::getline(inLBFile, singleLine)) {
        std::istringstream iss(singleLine);
        std::string timeStr;
        std::string name;
        if (std::getline(iss, timeStr, ',') && std::getline(iss, name)) {
            int mins = std::stoi(timeStr.substr(0,2));
            int secs = std::stoi(timeStr.substr(3, 2));
            int totalSecs = mins * 60 + secs;

            std::pair<int, std::string> player(totalSecs, name);
            leaders.push_back(player);
        }
    }
    inLBFile.close();

    if (gameWon_) {
        for (size_t i = 0; i < leaders.size(); ++i) {
            if (totalElapsedTime_ < leaders[i].first) {
                std::pair<int, std::string> user(totalElapsedTime_, playerName_);
                leaders.insert(leaders.begin() + i, user);
                leaders.pop_back();

                std::ofstream outLBFile("../files/leaderboard.txt");
                if (!outLBFile) {
                    throw std::runtime_error("Leaderboard text file could not be opened");
                }
                for (std::pair<int, std::string> entry : leaders) {
                    int mins = entry.first / 60;
                    int secs = entry.first % 60;
                    outLBFile << std::setw(2) << std::setfill('0') << mins << ":" << std::setw(2) <<
                            std::setfill('0') << secs << "," << entry.second << "\n";
                }

                leaders[i].second += "*";
                break;
            }
        }
    }

    std::ostringstream formatOutput;
    for (size_t i = 0; i < leaders.size(); ++i) {
        int mins = leaders[i].first / 60;
        int secs = leaders[i].first % 60;
        std::string name = leaders[i].second;

        formatOutput << (i + 1) << ".\t" << std::setw(2) << std::setfill('0') << mins << ":" <<
                std::setw(2) << std::setfill('0') << secs << "\t" << name << "\n\n";
    }

    return formatOutput.str();
}

void Game::resetGameData() {
    numMinesRemaining_ = numMines_;
    accumulatedTime_ = std::chrono::seconds(0);
    startTime_ = std::chrono::steady_clock::now();
    pausedByButton_ = false;
    pausedByLeaderboard_ = false;
    isEndGame = false;
    isDebugMode_ = false;
    gameWon_ = false;
    gameLost_ = false;
}

bool Game::isPaused() {
    return (pausedByButton_ || pausedByLeaderboard_);
}

bool Game::isGameOver() {
    return (gameWon_ || gameLost_);
}