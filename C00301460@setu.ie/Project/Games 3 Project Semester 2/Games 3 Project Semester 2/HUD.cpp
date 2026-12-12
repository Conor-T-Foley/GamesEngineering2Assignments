#include "HUD.h"

HUD::HUD() : 
	hudFont("ASSETS\\FONTS\\Jersey20-Regular.ttf"),
	currentHole(hudFont),
	currentClub(hudFont),
	currentScore(hudFont),
	parForHole(hudFont),
	shotsTakenThisHole(hudFont)
{
	HUDBackground.setSize(sf::Vector2f(260, 190));
	HUDBackground.setPosition(sf::Vector2f(20, 20));
	HUDBackground.setFillColor(sf::Color(0, 0, 0, 160));
	HUDBackground.setOutlineColor(sf::Color(255, 255, 255, 80));
	HUDBackground.setOutlineThickness(1.5f);

	setupText(currentHole, sf::Vector2f(30.0f, 18.0f));
	setupText(currentClub, sf::Vector2f(30.0f, 55.0f));
	setupText(parForHole, sf::Vector2f(30.0f, 92.0f));
	setupText(shotsTakenThisHole, sf::Vector2f(30.0f, 129.0f));
	setupText(currentScore, sf::Vector2f(30.0f, 166.0f));
}

void HUD::setupText(sf::Text& text, sf::Vector2f& position, int size)
{
	text.setCharacterSize(size);
	text.setFillColor(sf::Color::White);
	text.setOutlineColor(sf::Color::Black);
	text.setOutlineThickness(1.0f);
	text.setPosition(position);
}

void HUD::renderHUD(sf::RenderWindow& t_gameWindow)
{
	t_gameWindow.draw(HUDBackground);
	t_gameWindow.draw(currentHole);
	t_gameWindow.draw(currentClub);
	t_gameWindow.draw(parForHole);
	t_gameWindow.draw(shotsTakenThisHole);
	t_gameWindow.draw(currentScore);
}

void HUD::updateHUD(int holeNumber, std::string& clubName, int holePar, int shotsOnHole, int scoreRelativeToPar)
{
	currentHole.setString("Hole: " + std::to_string(holeNumber));
	currentClub.setString("Club: " + clubName);
	parForHole.setString("Par: " + std::to_string(holePar));
	shotsTakenThisHole.setString("Shots: " + std::to_string(shotsOnHole));
	std::string scoreString = scoreRelativeToPar == 0 ? "E" : (scoreRelativeToPar > 0 ? "+" : "") + std::to_string(scoreRelativeToPar);
	currentScore.setString("Score: " + scoreString);
}


