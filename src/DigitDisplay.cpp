#include "DigitDisplay.hpp"

DigitDisplay::DigitDisplay(int rows, int cols, int mines, const sf::Texture &digits) : rows_(rows),
    cols_(cols), mines_(mines), digits_(digits) {
    initializeDigitDisplays();
}

void DigitDisplay::draw(sf::RenderWindow& window) {
    for (sf::Sprite& digit : counterVec_) {
        window.draw(digit);
    }
    for (sf::Sprite& digit : timerMinsVec_) {
        window.draw(digit);
    }
    for (sf::Sprite& digit : timerSecsVec_) {
        window.draw(digit);
    }
}

void DigitDisplay::resetDigitDisplays() {
    initializeDigitDisplays();
}

void DigitDisplay::updateCounterSprites(int count) {
    counterVec_.clear();

    std::string countstr = std::to_string(count);

    if (countstr[0] == '-') {
        sf::Sprite negative;
        negative.setTexture(digits_);
        negative.setTextureRect(getGlyph(10));
        negative.setPosition(12, (32 * (rows_ + 0.5f)) + 16);
        counterVec_.push_back(negative);

        countstr = countstr.substr(1);
    }

    // while (countstr.size() < 3) // Add if I want to have same size for counter no matter what number

    for (size_t i = 0; i < countstr.size(); ++i) {
        sf::Sprite digit;
        digit.setTexture(digits_);

        int index = countstr[i] - '0';
        digit.setTextureRect(getGlyph(index));

        digit.setPosition((DIGIT_WIDTH * i) + 33, (32 * (rows_ + 0.5f)) + 16);
        counterVec_.push_back(digit);
    }
}

void DigitDisplay::updateTimerSprites(int mins, int secs) {
    timerMinsVec_.clear();
    timerSecsVec_.clear();

    std::string minstr = std::to_string(mins);
    while (minstr.size() < 2) {
        minstr = '0' + minstr;
    }

    std::string secstr = std::to_string(secs);
    while (secstr.size() < 2) {
        secstr = '0' + secstr;
    }

    for (size_t i = 0; i < minstr.size(); ++i) {
        sf::Sprite digit;
        digit.setTexture(digits_);

        int index = minstr[i] - '0';
        digit.setTextureRect(getGlyph(index));

        digit.setPosition((cols_ * 32 - 97) + (i * DIGIT_WIDTH), (32 * (rows_ + 0.5f)) + 16);
        timerMinsVec_.push_back(digit);
    }

    for (size_t i = 0; i < secstr.size(); ++i) {
        sf::Sprite digit;
        digit.setTexture(digits_);

        int index = secstr[i] - '0';
        digit.setTextureRect(getGlyph(index));

        digit.setPosition((cols_ * 32 - 54) + (i * DIGIT_WIDTH), (32 * (rows_ + 0.5f)) + 16);
        timerSecsVec_.push_back(digit);
    }
}

void DigitDisplay::initializeDigitDisplays() {
    updateCounterSprites(mines_);
    resetTimerSprites();
}

void DigitDisplay::resetTimerSprites() {
    timerMinsVec_.clear();
    timerSecsVec_.clear();

    for (size_t i = 0; i < 2; ++i) {
        sf::Sprite digit;
        digit.setTexture(digits_);
        digit.setTextureRect(getGlyph(0));
        digit.setPosition((cols_ * 32 - 97) + (i * DIGIT_WIDTH), (32 * (rows_ + 0.5f)) + 16);
        timerMinsVec_.push_back(digit);
    }

    for (size_t i = 0; i < 2; ++i) {
        sf::Sprite digit;
        digit.setTexture(digits_);
        digit.setTextureRect(getGlyph(0));
        digit.setPosition((cols_ * 32 - 54) + (i * DIGIT_WIDTH), (32 * (rows_ + 0.5f)) + 16);
        timerSecsVec_.push_back(digit);
    }
}

sf::IntRect DigitDisplay::getGlyph(int glyphIndex) {
    return sf::IntRect(glyphIndex * DIGIT_WIDTH, 0, DIGIT_WIDTH, DIGIT_HEIGHT);
}

