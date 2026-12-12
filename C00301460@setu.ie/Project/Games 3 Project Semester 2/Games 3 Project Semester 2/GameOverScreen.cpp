#include "GameOverScreen.h"

GameOverScreen::GameOverScreen() :
    font("ASSETS\\FONTS\\Jersey20-Regular.ttf"),
    titleText(font),
    scoreText(font),
    scoreLabel(font),
    exitButtonText(font)
{
    background.setFillColor(sf::Color(123, 130, 143, 255));
    background.setSize(sf::Vector2f(960, 540));
    background.setOrigin(background.getGeometricCenter());
    background.setPosition(sf::Vector2f(960, 540));

    titleText.setString("Game Over");
    titleText.setCharacterSize(96U);
    titleText.setFillColor(sf::Color::Red);
    titleText.setOutlineColor(sf::Color::Black);
    titleText.setOutlineThickness(2.0f);
    titleText.setPosition(sf::Vector2f(770, 350));

    scoreLabel.setString("Final Score");
    scoreLabel.setCharacterSize(50U);
    scoreLabel.setFillColor(sf::Color::White);
    scoreLabel.setOutlineColor(sf::Color::Black);
    scoreLabel.setOutlineThickness(1.5f);
    scoreLabel.setPosition(sf::Vector2f(860, 480));

    scoreText.setCharacterSize(70U);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setOutlineColor(sf::Color::Black);
    scoreText.setOutlineThickness(2.0f);
    scoreText.setPosition(sf::Vector2f(880, 530));

    exitButton.setFillColor(sf::Color::White);
    exitButton.setSize(sf::Vector2f(240, 70));
    exitButton.setOutlineColor(sf::Color(5, 55, 242, 255));
    exitButton.setOutlineThickness(2.0f);
    exitButton.setOrigin(exitButton.getGeometricCenter());
    exitButton.setPosition(sf::Vector2f(960, 680));

    exitButtonText.setString("Exit");
    exitButtonText.setCharacterSize(70U);
    exitButtonText.setFillColor(sf::Color::Red);
    exitButtonText.setOutlineColor(sf::Color::Black);
    exitButtonText.setOutlineThickness(2.0f);
    exitButtonText.setPosition(sf::Vector2f(910, 630));
}

void GameOverScreen::show(int t_scoreRelativeToPar)
{
    scoreText.setString(getScoreString(t_scoreRelativeToPar));

    if (t_scoreRelativeToPar < 0)
    {
        scoreText.setFillColor(sf::Color::Green);
    }
    else if (t_scoreRelativeToPar == 0)
    {
        scoreText.setFillColor(sf::Color::White);
    }
    else
    {
        scoreText.setFillColor(sf::Color::Red);
    }
}

void GameOverScreen::render(sf::RenderWindow& t_gameWindow)
{
    t_gameWindow.draw(background);
    t_gameWindow.draw(titleText);
    t_gameWindow.draw(scoreLabel);
    t_gameWindow.draw(scoreText);
    t_gameWindow.draw(exitButton);
    t_gameWindow.draw(exitButtonText);
}

void GameOverScreen::update(sf::RenderWindow& t_gameWindow)
{
    sf::Vector2i mousePos = sf::Mouse::getPosition(t_gameWindow);
    sf::Vector2f mousePosFloat(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

    if (exitButton.getGlobalBounds().contains(mousePosFloat))
    {
        exitButton.setFillColor(sf::Color::Green);
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
        {
            t_gameWindow.close();
        }
    }
    else
    {
        exitButton.setFillColor(sf::Color::White);
    }
}

std::string GameOverScreen::getScoreString(int t_score)
{
    if (t_score == 0)
    {
        return "Even par";
    }
    std::string sign = t_score > 0 ? "+" : "";
    return sign + std::to_string(t_score);
}