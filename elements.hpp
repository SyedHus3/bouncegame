#pragma once
#include <SFML/Graphics.hpp>

sf::ConvexShape makeRoundedRect(sf::Vector2f size, float radius);
void centerTextInRect(sf::Text& text, const sf::FloatRect& rect);
