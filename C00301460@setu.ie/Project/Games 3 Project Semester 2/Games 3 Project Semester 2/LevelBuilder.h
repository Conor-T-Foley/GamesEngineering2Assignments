#pragma once
#include <SFML/Graphics.hpp>
#include <fstream>

enum class LevelElement
{
	None,
	TeeBox,
	Green,
	Hole,
	Bunker,
	WaterHazard,
	Fairway,
	Tree
};

struct Tree
{
	sf::RectangleShape treePlaceholder;
};

struct Bunker
{
	sf::CircleShape bunkerShape;
};

struct WaterHazard
{
	sf::CircleShape waterShape;
};

struct Fairway
{
	sf::RectangleShape fairwayShape;
};

class LevelBuilder
{
public:
	LevelBuilder();

	void renderLevelBuilder(sf::RenderWindow& t_gameWindow);

	void processEvents(const sf::Event& t_event, sf::RenderWindow& t_gameWindow);

	void handleMouseClicks(sf::Vector2f t_mousePosition);
	void handleMouseRelease();
	void handleMouseRightCicks(sf::Vector2f t_mousePosition);

	void updateLevelBiulder(sf::RenderWindow& t_gameWindow);

	void scaleShape(sf::Shape& t_shape, float t_scaleAmmountX, float t_scaleAmmountY);

	void rotateShape(sf::Shape& t_shape, float t_rotationAmmount);

	void saveToYamlFile(const std::string& t_filePath);

	void updateUI(); 

private:
	sf::RectangleShape levelBackground;

	sf::RectangleShape teeBox;
	bool levelHasTeeBox = false;

	sf::CircleShape green;
	bool levelHasGreen = false;

	sf::CircleShape hole;
	bool levelHasHole = false;

	std::vector<Bunker> bunkers;
	bool levelHasBunker = false;

	std::vector<WaterHazard> waterHazards;
	bool levelHasWaterHazard = false;

	std::vector<Fairway> fairways;
	bool levelHasFairway = false;

	std::vector<Tree> trees;
	bool levelHasTree = false;
	bool isDraggingElement = false;

	const sf::Color ROUGH_COLOUR = { 27,196,47,255 };
	const sf::Color TEEBOX_COLOUR = { 10,170,24,255 };
	const sf::Color GREEN_COLOUR = { 10,130,24,255 };
	const sf::Color HOLE_COLOUR = sf::Color::Black;
	const sf::Color BUNKER_COLOUR = { 171,118,12,255 };
	const sf::Color WATER_COLOUR = { 12,107,171,255 };
	const sf::Color FAIRWAY_COLOUR = { 21,230,45,255 };
	const sf::Color TREE_COLOUR{ 0, 100, 0, 255 };
	const sf::Vector2f TEEBOX_SIZE = { 60.0f, 40.0f };
	const sf::Vector2f FAIRWAY_SIZE = { 400,800 };
	const float GREEN_RADIUS = 80.0f;
	const float HOLE_RADIUS = 5.0f;
	const float BUNKER_RADIUS = 50.0f;
	const float WATER_HAZARD_RADIUS = 50.0f;
	const sf::Vector2f TREE_SIZE{ 32.0f, 64.0f };

	LevelElement dragAndMoveTarget = LevelElement::None;
	LevelElement currentSelected = LevelElement::TeeBox;
	sf::Shape* draggedShape = nullptr;


	sf::Font UIFont;
	sf::RectangleShape UIBox;
	sf::Text currentSelectionText;
	sf::Text instructionsText;
	sf::Text instructionsText2;

	int levelCount = 2;
};

