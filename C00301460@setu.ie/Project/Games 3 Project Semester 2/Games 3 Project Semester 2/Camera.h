#pragma once
#include <SFML/Graphics.hpp>

class Camera
{
public:
	Camera();

	void setupCamera(sf::RenderWindow& t_window, sf::Vector2f t_ballPosition);

	void updateCamera(sf::Vector2f t_ballPosition, bool t_isBallMoving);

	void applyGameView(sf::RenderWindow& t_gameWindow);

	void applyHUDView(sf::RenderWindow& t_gameWindow);

	void toggleAimingMode();

private:
	sf::View gameView;
	sf::View HUDView;

	const float ZOOMED_VIEW_WIDTH = 400.0f;
	const float ZOOMED_VIEW_HEIGHT = 225.0f;
	const float AIM_VIEW_WIDTH = 1920.0f;
	const float AIM_VIEW_HEIGHT = 1080.0f;

	bool isInAimingMode = false;
	bool isBallMoving = false;
	sf::Vector2f lastBallPosition;
};

