#pragma once
#include <SFML/Graphics.hpp>

class HUD
{
private:
	sf::Font hudFont;

	sf::RectangleShape HUDBackground;

	sf::Text currentHole;
	sf::Text currentClub;
	sf::Text currentScore;
	sf::Text parForHole;
	sf::Text shotsTakenThisHole;

public:
	HUD();

	void setupText(sf::Text& text, sf::Vector2f& position, int size = 26U);

	void renderHUD(sf::RenderWindow& t_gameWindow);

	void updateHUD(int holeNumber, std::string& clubName, int holePar, int shotsOnHole, int scoreRelativeToPar);

};

