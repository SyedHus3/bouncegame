#pragma once
#include "highscore_calc.hpp"
#include <SFML/Graphics.hpp>
#include <random>

class ZenMode
{
public:
    ZenMode();

    void start(sf::RenderWindow& window);   // called when picked from the menu
    void handleEvent(const sf::Event& event, sf::RenderWindow& window);
    void update(float dt, sf::RenderWindow& window, HighScoreManager& highscore);
    void draw(sf::RenderWindow& window, const HighScoreManager& highscore) const;

private:
    sf::ConvexShape paddle;
    sf::CircleShape ball;
    sf::Vector2f ballVelocity;  // pixels per second
    bool waiting = true;
    bool movingLeft = false;
    bool movingRight = false;
    int score = 0;

    std::mt19937 rng;
};
