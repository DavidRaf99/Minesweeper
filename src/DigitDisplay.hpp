#pragma once

#include "Constants.hpp"
#include "TextureManager.hpp"

#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

class DigitDisplay {
public:
    DigitDisplay(int rows, int cols, int mines, const sf::Texture& digits);
    void draw(sf::RenderWindow& window);
    void resetDigitDisplays();
    void updateCounterSprites(int count);
    void updateTimerSprites(int mins, int secs);

private:
    void initializeDigitDisplays();
    void resetTimerSprites();
    sf::IntRect getGlyph(int glyphIndex);

    int rows_;
    int cols_;
    int mines_;
    const sf::Texture& digits_;
    std::vector<sf::Sprite> counterVec_;
    std::vector<sf::Sprite> timerMinsVec_;
    std::vector<sf::Sprite> timerSecsVec_;
};