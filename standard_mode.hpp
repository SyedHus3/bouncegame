#pragma once
#include <SFML/Graphics.hpp>

class StandardMode
{
public:
    explicit StandardMode(const sf::Font& font);

    void start(sf::RenderWindow& window);
    void handleEvent(const sf::Event& event, sf::RenderWindow& window);
    void update(float dt, sf::RenderWindow& window);
    void draw(sf::RenderWindow& window) const;

private:
    sf::Text placeholder;
};
