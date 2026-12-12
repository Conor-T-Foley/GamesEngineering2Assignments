#include "Camera.h"

Camera::Camera()
{
	gameView.setSize(sf::Vector2f(ZOOMED_VIEW_WIDTH, ZOOMED_VIEW_HEIGHT));
}

void Camera::setupCamera(sf::RenderWindow& t_window, sf::Vector2f t_ballPosition)
{
	lastBallPosition = t_ballPosition;
	gameView.setCenter(t_ballPosition);
	HUDView = t_window.getDefaultView();
}

void Camera::updateCamera(sf::Vector2f t_ballPosition, bool t_isBallMoving)
{
	isBallMoving = t_isBallMoving;

	if (isBallMoving)
	{
		isInAimingMode = false;
	}

	if (!t_isBallMoving)
	{
		lastBallPosition = t_ballPosition;
	}

	if (isInAimingMode)
	{
		gameView.setSize(sf::Vector2f(AIM_VIEW_WIDTH, AIM_VIEW_HEIGHT));
		gameView.setCenter(sf::Vector2f(AIM_VIEW_WIDTH / 2, AIM_VIEW_HEIGHT / 2));
	}
	else if (t_isBallMoving)
	{
		gameView.setSize(sf::Vector2f(ZOOMED_VIEW_WIDTH, ZOOMED_VIEW_HEIGHT));
		gameView.setCenter(t_ballPosition);
	}
	else
	{
		gameView.setSize(sf::Vector2f(ZOOMED_VIEW_WIDTH, ZOOMED_VIEW_HEIGHT));
		gameView.setCenter(lastBallPosition);
	}
}

void Camera::applyGameView(sf::RenderWindow& t_gameWindow)
{
	t_gameWindow.setView(gameView);
}

void Camera::applyHUDView(sf::RenderWindow& t_gameWindow)
{
	t_gameWindow.setView(HUDView);
}

void Camera::toggleAimingMode()
{
	isInAimingMode = !isInAimingMode;
}
