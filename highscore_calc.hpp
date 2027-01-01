#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class HighScoreManager
{
    public:
        int ZenHighScore = 0;
        int standardHighScore = 0;
        sf::Text highScoreText;
        sf::Text scoreText;


        //constuctor
        HighScoreManager(const sf::Font& font);
        

        void updateZen(int score);
        void updateStandard(int score);
        void updateScore(int score);

        void load();
        void save();
};


