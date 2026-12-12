#pragma once
#include <SFML/Graphics.hpp>
#include "GameState.h"

class GameOverScreen
{
public:
    GameOverScreen();

    void show(int t_scoreRelativeToPar);
    void render(sf::RenderWindow& t_gameWindow);
    void update(sf::RenderWindow& t_gameWindow);

private:
    sf::Font font;
    sf::RectangleShape background;

    sf::Text titleText;
    sf::Text scoreText;
    sf::Text scoreLabel;

    sf::RectangleShape exitButton;
    sf::Text exitButtonText;

    std::string getScoreString(int t_score);
};