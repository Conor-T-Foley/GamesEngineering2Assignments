#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>

struct BallPhysics
{
	int maxBounces;
	float bounceDampening;
	float rollFriction;
	float maxBounceHeight;
};

class Ball
{
private:
	sf::CircleShape ballShape;

	bool isMoving{ false };
	sf::Vector2f target{ 0.0,0.0 };
	sf::Vector2f targetAfterPower;
	sf::Vector2f ballStartPosition;

	float ballSpeed = 150.0f;
	float maxScale = 7.0f;

	sf::Vector2f ballVelocity;
	bool isInFlight = true;
	int bounceCount = 0;
	int maxBounces = 4;
	float maxBounceHeight = 300.0f;
	float bounceDamping = 0.5f;
	float rollFriction = 0.98f;
	float height = 0.0f;
	float heightVelocity = 0.0f;
	float heightGravity = 600.0f;

	bool isBallVisible = true;

	sf::Vector2f resetPosition{950.0f, 960.0f};
	
public:

	Ball();

	void render(sf::RenderWindow& t_gameWindow);

	void setTarget(sf::Vector2f t_target);

	void startShot(sf::Vector2f t_target, float t_shotPower, BallPhysics t_ballPhysics);

	void updateBall(sf::Time t_deltaTime);

	float length(sf::Vector2f t_toTarget);

	void resetBall();

	sf::Vector2f getPosition();

	bool isBallMoving();

	void placeBallOnGreenForDebug();

	void stopBallAtPosition(sf::Vector2f t_position);

	void setMaxScaleFromClub(float t_maxScale);

	bool isBallInFlight();

	float getBallHeight();

	void setVisible(bool t_visible);
	bool isVisible();

	void setResetPosition(sf::Vector2f t_resetPosition);
};

