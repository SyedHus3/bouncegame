#pragma once
#include <SFML/Graphics.hpp>
#include <optional>
#include "common.hpp"


//Defining the things used in main menu
class MainMenu
{
public:
    explicit MainMenu(const sf::Font& font);

    // returns the mode that was clicked, or nothing
    std::optional<GameState> handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void update(const sf::RenderWindow& window);
    void draw(sf::RenderWindow& window) const;

private:
    sf::Text title;
    sf::ConvexShape zenButton;
    sf::Text zenText;
    sf::ConvexShape standardButton;
    sf::Text standardText;
};
