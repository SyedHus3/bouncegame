#include "highscore_calc.hpp"

HighScoreManager::HighScoreManager(const sf::Font& font) : scoreText(font, "Score: 0", 18), highScoreText(font, "High Score: 0", 18)
{
    scoreText.setFillColor(sf::Color::Black);
    scoreText.setPosition({20.f,20.f});


    highScoreText.setFillColor(sf::Color::Black);
    highScoreText.setPosition({20.f,60.f});
}


void HighScoreManager::updateZen(int score){
    scoreText.setString("Score: " + std::to_string(score));
    if(score > ZenHighScore){
        ZenHighScore = score;
        highScoreText.setString("High Score: " + std::to_string(ZenHighScore));
    }
}

void HighScoreManager::updateStandard(int score){
    scoreText.setString("Score: " + std::to_string(score));
    if(score > standardHighScore){
        standardHighScore = score;
        highScoreText.setString("High Score: " + std::to_string(standardHighScore));
    }
}