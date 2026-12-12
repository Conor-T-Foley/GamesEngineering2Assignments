#pragma once
#include <SFML/Graphics.hpp>
#include "Ball.h"

enum PuttingShotState {
	PUTT_IDLE,
	PUTT_SELECTING_POWER,
	PUTT_SELECTING_ACCURACY,
	PUTT_EXECUTING
};

class Putting
{
private:
	sf::CircleShape theGreen;
	sf::CircleShape hole;
	sf::CircleShape aimPoint;
	sf::RectangleShape aimLine;

	sf::RectangleShape powerBar;
	sf::RectangleShape powerSelectLine;
	sf::RectangleShape powerIndicator;
	sf::RectangleShape perfectPuttZone;

	std::vector<sf::RectangleShape> gridLinesHorizontal;
	std::vector<sf::RectangleShape> gridLinesVertical;

	Ball* ballReference;
	int* shotCounter;
	BallPhysics puttingPhysics = { 0,0.0f,0.99,0.0f };
	PuttingShotState currentShotState;

	bool isPowerBarMoving;
	sf::Vector2f powerBarDirection;
	float powerBarSpeed;
	float powerBarHeight;
	float puttPower;
	float puttAccuracy;
	float puttCurve = 0.0f;

	const float POWER_BAR_TOP_Y = 400.0f;
	const float POWER_BAR_BOTTOM_Y = 700.0f;
	const float POWER_SELECT_LINE_X = 1815.0f;
	const float POWER_SELECT_LINE_START_Y = 700.0f;

	const sf::Color INDICATOR_COLOUR_HIGH_POWER = { 250,0,0,100 };
	const sf::Color INDICATOR_COLOUR_MID_POWER = { 255,255,0,100 };
	const sf::Color INDICATOR_COLOUR_LOW_POWER = { 0,255,0,100 };


	sf::Vector2f ballWorldPosition; 
	sf::Vector2f holeWorldPosition;
	sf::Vector2f ballScreenPosition;
	sf::Vector2f holeScreenPosition;

	float viewScale;

	bool wasMousePressed;

public:
	Putting();

	void createGrid();

	void render(sf::RenderWindow& t_gameWindow);

	void enterPutting(Ball* t_ball, sf::Vector2f t_holePosition, int* t_shotCounter);

	void handleInput(sf::Time t_deltaTime);

	void updatePuttingPowerBar(sf::Time t_deltaTime);

	void lockPuttPower();

	void lockPuttAccuracy();

	void executePutt();

	void updateBallOnGreen(sf::Time t_deltaTime);

	void resetPuttPowerBar();

	void exitPuttingMode();

	bool isPuttComplete();

	bool isBallInHole();

	void updatePutting(sf::Time t_deltaTime);
};

