#pragma once
#include <SFML/Graphics.hpp>
#include "Yaml.hpp"

class Level
{
public:
	Level();

	void renderLevel(sf::RenderWindow& t_gamewindow);
	void renderDebug(sf::RenderWindow& t_gameWindow);

	bool isBallOnGreen(sf::Vector2f t_ballPosition);

	sf::Vector2f getHolePosition();

	bool isPointInEllipse(sf::Vector2f t_ballPosition, sf::CircleShape& t_ellipse);
	bool isBallInWater(sf::Vector2f t_ballPosition);
	bool isBallInBunker(sf::Vector2f t_ballPosition);

	bool checkTreeCollision(sf::Vector2f t_ballPosition, sf::Vector2f& ballRestingPosition);

	bool isBallInHole(sf::Vector2f t_ballPosition);

	void loadLevelDataFromFile(const std::string& t_filePath);

	sf::Vector2f getTeeBoxPosition();

	int getParScoreForLevel();

private:
	// -- Colours -- //
	const sf::Color backgroundColour{ 27,196,47,255 };
	const sf::Color fairwayColour{ 21,230,45,255 };
	const sf::Color greenColour{ 10,130,24,255 };
	const sf::Color bunkerColour{ 171,118,12,255 };
	const sf::Color waterColour{ 12,107,171,255 };
	const sf::Color teeBoxColour{ 10,170,24,255 };

	//-- Hole --//
	sf::CircleShape hole;
	const float BALL_IN_HOLE_RADIUS = 5.0f;

	//-- Background --//
	sf::RectangleShape levelBackground;
	sf::Vector2f BACKGROUND_SIZE = { 1920,1080 };

	//-- Green --//
	sf::CircleShape green;
	
	//-- Fairway --//
	sf::Texture fairwayTexture;
	std::vector<sf::RectangleShape> fairways;

	//-- TeeBox --//
	sf::RectangleShape teeBox;

	//-- Bunker --//
	std::vector<sf::CircleShape> bunkers;

	//-- Water Hazard --//
	std::vector<sf::CircleShape> waterHazards;

	//-- Trees --//
	sf::Texture treeTexture;
	std::vector<sf::Sprite> treeSprites;
	const float OFFSET_FOR_BALL_FROM_TREE = 20.0f;
	const float TREE_COLLISION_RADIUS = 32.0f;
	const float TREE_CROWN_OFFSET = 0.4f;

	//-- Rough --//
	sf::Texture roughTexture;
	
	int parScore = 0;
};

