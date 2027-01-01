#include "standard_mode.hpp"
#include "common.hpp"
#include "elements.hpp"
#include "highscore_calc.hpp"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//When You do make this mode, use highScore.updateStandard(score) function to record the highscore. Do put it in the same function where increment score (Score++), after it tho. GL.
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
StandardMode::StandardMode(const sf::Font& font)
    : placeholder(font, "COMING SOON", 40)
{
    placeholder.setFillColor(sf::Color::Black);
    centerTextInRect(placeholder, {{0.f, 0.f}, {windowWidth, windowHeight}});
}

void StandardMode::start(sf::RenderWindow& window)
{
    window.setTitle("Standard Mode");
    // Later: reset and spawn your blocks here
}

void StandardMode::handleEvent(const sf::Event&, sf::RenderWindow&) {}

void StandardMode::update(float, sf::RenderWindow&) {}

void StandardMode::draw(sf::RenderWindow& window) const
{
    window.draw(placeholder);
}
