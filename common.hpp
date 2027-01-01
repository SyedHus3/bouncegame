#pragma once
#include <SFML/Graphics.hpp>

// Things that every file needs to agree on
inline constexpr float windowWidth = 800.f;
inline constexpr float windowHeight = 800.f;
inline const sf::Color beige(0xF5F0DCFF);




enum class GameState
{
    MainMenu,
    Zen,
    Standard
};
