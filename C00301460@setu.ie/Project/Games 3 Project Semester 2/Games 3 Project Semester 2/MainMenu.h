#pragma once
#include "SFML/Graphics.hpp"
#include "GameState.h"

class MainMenu
{
public:
	MainMenu();

	void renderMenu(sf::RenderWindow& t_gameWindow);

	void updateMenu(sf::RenderWindow& t_gameWindow, GameState& t_currentState);

private:
	sf::RectangleShape menuBackground;
	sf::Text titleText;
	sf::Font titleFont;

	sf::Text playButtonText;
	sf::Text optionsButtonText;
	sf::Text exitButtonText;
	sf::Text levelBuilderButtonText;

	sf::RectangleShape playButton;
	sf::RectangleShape optionsButton;
	sf::RectangleShape exitButton;
	sf::RectangleShape levelBuilderButton;
};

