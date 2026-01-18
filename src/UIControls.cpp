#include "UIControls.hpp"

UIControls::UIControls(int rows, int cols, TextureManager& textMgr) : rows_(rows), cols_(cols), textMgr_(textMgr) {
    faceButton_.setTexture(textMgr_.get("happy"));
    faceButton_.setPosition((cols_/2.0f * 32) - 32, (rows_ + 0.5f) * 32);

    debugButton_.setTexture(textMgr_.get("debug"));
    debugButton_.setPosition((cols_ * 32) - 304, (rows_ + 0.5f) * 32);

    pauseplayButton_.setTexture(textMgr_.get("pause"));
    pauseplayButton_.setPosition((cols_ * 32) - 240, (rows_ + 0.5f) * 32);

    leaderboardButton_.setTexture(textMgr_.get("leaderboard"));
    leaderboardButton_.setPosition((cols_ * 32) - 176, (rows_ + 0.5f) * 32);
}

void UIControls::draw(sf::RenderWindow& window) {
    window.draw(faceButton_);
    window.draw(debugButton_);
    window.draw(pauseplayButton_);
    window.draw(leaderboardButton_);
}

sf::Sprite& UIControls::getFaceButton() {
    return faceButton_;
}
sf::Sprite& UIControls::getDebugButton() {
    return debugButton_;
}
sf::Sprite& UIControls::getPausePlayButton() {
    return pauseplayButton_;
}
sf::Sprite& UIControls::getLeaderboardButton() {
    return leaderboardButton_;
}

void UIControls::updateFaceButton(bool gameWon, bool gameLost) {
    if (gameWon) {
        faceButton_.setTexture(textMgr_.get("win"));
    }
    else if (gameLost) {
        faceButton_.setTexture(textMgr_.get("lose"));
    }
    else {
        faceButton_.setTexture(textMgr_.get("happy"));
    }
}
void UIControls::updatePausePlayButton(bool isPaused) {
    if (isPaused) {
        pauseplayButton_.setTexture(textMgr_.get("play"));
    }
    else {
        pauseplayButton_.setTexture(textMgr_.get("pause"));
    }
}





