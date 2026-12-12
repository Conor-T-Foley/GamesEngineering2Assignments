#include "MainMenu.h"
#include <iostream>
#include "GameState.h"

MainMenu::MainMenu() :
    titleFont("ASSETS\\FONTS\\Jersey20-Regular.ttf"),
    titleText(titleFont),
    optionsButtonText(titleFont),
    playButtonText(titleFont),
    exitButtonText(titleFont),
    levelBuilderButtonText(titleFont)
{

    titleText.setString("Under Par Golf");
    titleText.setPosition(sf::Vector2f{ 695.0f, 270.0f });
    titleText.setCharacterSize(96U);
    titleText.setOutlineColor(sf::Color::Black);
    titleText.setFillColor(sf::Color::Red);
    titleText.setOutlineThickness(2.0f);

    menuBackground.setFillColor(sf::Color(123, 130, 143, 255));
    menuBackground.setSize(sf::Vector2f(960, 540));
    menuBackground.setPosition(sf::Vector2f(480, 270));

    playButtonText.setString("Play!");
    playButtonText.setPosition(sf::Vector2f(895.0f, 380.0f));
    playButtonText.setCharacterSize(70U);
    playButtonText.setOutlineColor(sf::Color::Black);
    playButtonText.setFillColor(sf::Color::Red);
    playButtonText.setOutlineThickness(2.0f);

    playButton.setFillColor(sf::Color::White);
    playButton.setSize(sf::Vector2f(240, 70));
    playButton.setOutlineColor(sf::Color(5, 55, 242, 255));
    playButton.setOutlineThickness(2.0f);
    playButton.setOrigin(playButton.getGeometricCenter());
    playButton.setPosition(sf::Vector2f(960, 430));

    optionsButtonText.setString("Options");
    optionsButtonText.setPosition(sf::Vector2f(860.0f, 480.0f));
    optionsButtonText.setCharacterSize(70U);
    optionsButtonText.setOutlineColor(sf::Color::Black);
    optionsButtonText.setFillColor(sf::Color::Red);
    optionsButtonText.setOutlineThickness(2.0f);

    optionsButton.setFillColor(sf::Color::White);
    optionsButton.setSize(sf::Vector2f(240, 70));
    optionsButton.setOutlineColor(sf::Color(5, 55, 242, 255));
    optionsButton.setOutlineThickness(2.0f);
    optionsButton.setOrigin(playButton.getGeometricCenter());
    optionsButton.setPosition(sf::Vector2f(960, 530));

    levelBuilderButtonText.setString("Level Builder");
    levelBuilderButtonText.setPosition(sf::Vector2f(865.0f, 600.0f));
    levelBuilderButtonText.setCharacterSize(40U);
    levelBuilderButtonText.setOutlineColor(sf::Color::Black);
    levelBuilderButtonText.setFillColor(sf::Color::Red);
    levelBuilderButtonText.setOutlineThickness(2.0f);

    levelBuilderButton.setFillColor(sf::Color::White);
    levelBuilderButton.setSize(sf::Vector2f(240, 70));
    levelBuilderButton.setOutlineColor(sf::Color(5, 55, 242, 255));
    levelBuilderButton.setOutlineThickness(2.0f);
    levelBuilderButton.setOrigin(levelBuilderButton.getGeometricCenter());
    levelBuilderButton.setPosition(sf::Vector2f(960, 630));

    exitButtonText.setString("Exit");
    exitButtonText.setPosition(sf::Vector2f(905.0f, 680.0f));
    exitButtonText.setCharacterSize(70U);
    exitButtonText.setOutlineColor(sf::Color::Black);
    exitButtonText.setFillColor(sf::Color::Red);
    exitButtonText.setOutlineThickness(2.0f);

    exitButton.setFillColor(sf::Color::White);
    exitButton.setSize(sf::Vector2f(240, 70));
    exitButton.setOutlineColor(sf::Color(5, 55, 242, 255));
    exitButton.setOutlineThickness(2.0f);
    exitButton.setOrigin(playButton.getGeometricCenter());
    exitButton.setPosition(sf::Vector2f(960, 730));
}

void MainMenu::renderMenu(sf::RenderWindow& t_gameWindow)
{
	t_gameWindow.draw(menuBackground);
    t_gameWindow.draw(titleText);
    t_gameWindow.draw(playButton);
    t_gameWindow.draw(playButtonText);
    t_gameWindow.draw(optionsButton);
    t_gameWindow.draw(optionsButtonText);
    t_gameWindow.draw(exitButton);
    t_gameWindow.draw(exitButtonText);
    t_gameWindow.draw(levelBuilderButton);
    t_gameWindow.draw(levelBuilderButtonText);
}

void MainMenu::updateMenu(sf::RenderWindow& t_gameWindow, GameState& t_currentState)
{
    sf::Vector2i mousePos = sf::Mouse::getPosition(t_gameWindow);
    sf::Vector2f mousePosFloat(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

    if (playButton.getGlobalBounds().contains(mousePosFloat))
    {
        playButton.setFillColor(sf::Color::Green);
        
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
        {
            t_currentState = PLAYING;
        }
    }
    else
    {
        playButton.setFillColor(sf::Color::White);
    }

    if (optionsButton.getGlobalBounds().contains(mousePosFloat))
    {
        optionsButton.setFillColor(sf::Color::Green);
    }
    else
    {
        optionsButton.setFillColor(sf::Color::White);
    }

    if (exitButton.getGlobalBounds().contains(mousePosFloat))
    {
        exitButton.setFillColor(sf::Color::Green);

        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
        {
            t_currentState = GAME_OVER;
        }
    }
    else
    {
        exitButton.setFillColor(sf::Color::White);
    }

    if (levelBuilderButton.getGlobalBounds().contains(mousePosFloat))
    {
        levelBuilderButton.setFillColor(sf::Color::Green);

        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
        {
            t_currentState = BUILDING;
        }
    }
    else
    {
        levelBuilderButton.setFillColor(sf::Color::White);
    }
}

