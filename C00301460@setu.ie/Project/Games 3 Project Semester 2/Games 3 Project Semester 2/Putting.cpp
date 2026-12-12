#include "Putting.h"
#include <iostream>

Putting::Putting()
{
	currentShotState = PUTT_IDLE;
	isPowerBarMoving = false;
	powerBarDirection = { 0,-1 };
	powerBarSpeed = 100.0f;
	powerBarHeight = 300.0f;
	puttPower = 0.0f;
	puttAccuracy = 1.0f;
	viewScale = 5.0f;
	wasMousePressed = false;
	ballReference = nullptr;

	theGreen.setRadius(500.0f);
	theGreen.setFillColor(sf::Color(34, 139, 34, 255));
	theGreen.setPosition(sf::Vector2f(960 - 500, 540 - 500));

	hole.setRadius(15.0f);
	hole.setFillColor(sf::Color::Black);
	hole.setOrigin(sf::Vector2f(hole.getRadius(), hole.getRadius()));

	aimPoint.setRadius(8.0f);
	aimPoint.setFillColor(sf::Color::Transparent);
	aimPoint.setOutlineColor(sf::Color::White);
	aimPoint.setOutlineThickness(2.0f);
	aimPoint.setOrigin(sf::Vector2f(aimPoint.getRadius(), aimPoint.getRadius()));

	aimLine.setSize(sf::Vector2f(3.0f, 0.0f));
	aimLine.setFillColor(sf::Color(255, 255, 255, 100));

	powerBar.setSize(sf::Vector2f(50, powerBarHeight));
	powerBar.setFillColor(sf::Color(50, 50, 50));
	powerBar.setPosition(sf::Vector2f(1820, 400));

	powerSelectLine.setSize(sf::Vector2f(60, 3));
	powerSelectLine.setFillColor(sf::Color::Red);
	powerSelectLine.setPosition(sf::Vector2f(POWER_SELECT_LINE_X, POWER_SELECT_LINE_START_Y));

	powerIndicator.setSize(sf::Vector2f(50, 0));
	powerIndicator.setFillColor(sf::Color::Cyan);
	powerIndicator.setPosition(sf::Vector2f(1820, 700));

	perfectPuttZone.setSize(sf::Vector2f(50, 20));
	perfectPuttZone.setFillColor(sf::Color(0, 255, 0, 100));
	perfectPuttZone.setPosition(sf::Vector2f(1820, 550));

	createGrid();
}

void Putting::createGrid()
{
	int gridSpacing = 100;

	for (int y = 100; y < 1080; y += gridSpacing)
	{
		sf::RectangleShape line;
		line.setSize(sf::Vector2f(1920.0f, 1.0f));
		line.setPosition(sf::Vector2f(0, y));
		line.setFillColor(sf::Color(255, 255, 255, 50));
		gridLinesHorizontal.push_back(line);
	}

	for (int x = 100; x < 1920; x += gridSpacing)
	{
		sf::RectangleShape line;
		line.setSize(sf::Vector2f(1, 1080));
		line.setPosition(sf::Vector2f(x, 0));
		line.setFillColor(sf::Color(255, 255, 255, 20));
		gridLinesVertical.push_back(line);
	}
}

void Putting::render(sf::RenderWindow& t_gameWindow)
{
	t_gameWindow.clear(sf::Color(25, 100, 25));

	t_gameWindow.draw(theGreen);

	for (auto& line : gridLinesHorizontal)
		t_gameWindow.draw(line);
	for (auto& line : gridLinesVertical)
		t_gameWindow.draw(line);

	t_gameWindow.draw(hole);

	if (currentShotState == PUTT_IDLE && ballReference && !ballReference->isBallMoving())
	{
		sf::Vector2f ballPos = ballScreenPosition;
		sf::Vector2f aimPos = aimPoint.getPosition();
		sf::Vector2f direction = aimPos - ballPos;
		float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
		float angle = std::atan2(direction.y, direction.x) * 180.0f / 3.14159f;

		aimLine.setSize(sf::Vector2f(length, 3));
		aimLine.setPosition(ballPos);
		aimLine.setRotation(sf::degrees(angle));

		t_gameWindow.draw(aimLine);
		t_gameWindow.draw(aimPoint);
	}

	if (ballReference)
	{
		sf::CircleShape ballOnScreen;
		ballOnScreen.setRadius(5.0f);
		ballOnScreen.setFillColor(sf::Color::White);
		ballOnScreen.setPosition(ballScreenPosition - sf::Vector2f(5, 5));
		t_gameWindow.draw(ballOnScreen);
	}

	t_gameWindow.draw(powerBar);
	if (currentShotState == PUTT_SELECTING_ACCURACY)
	{
		t_gameWindow.draw(perfectPuttZone);
	}
	t_gameWindow.draw(powerIndicator);
	t_gameWindow.draw(powerSelectLine);
}

void Putting::enterPutting(Ball* t_ball, sf::Vector2f t_holePosition, int* t_shotCounter)
{
	ballReference = t_ball;
	shotCounter = t_shotCounter;

	ballWorldPosition = t_ball->getPosition();
	holeWorldPosition = t_holePosition;

	ballScreenPosition = sf::Vector2f(960, 540);

	sf::Vector2f worldOffset = holeWorldPosition - ballWorldPosition;

	holeScreenPosition = ballScreenPosition + (worldOffset * viewScale);

	hole.setPosition(holeScreenPosition);

	aimPoint.setPosition(holeScreenPosition);

	currentShotState = PUTT_IDLE;
	resetPuttPowerBar();
}

void Putting::handleInput(sf::Time t_deltaTime)
{
	if (currentShotState == PUTT_IDLE && ballReference && !ballReference->isBallMoving())
	{
		sf::Vector2f direction = { 0.0f,0.0f };
		float aimSpeed = 200.0f;

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) direction.y -= 1;
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) direction.y += 1;
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) direction.x -= 1;
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) direction.x += 1;

		aimPoint.move(direction * aimSpeed * t_deltaTime.asSeconds());


		sf::Vector2f toAim = aimPoint.getPosition() - ballScreenPosition;
		float distToAim = std::sqrt(toAim.x * toAim.x + toAim.y * toAim.y);

		if (distToAim > 500.0f)
		{
			toAim = (toAim / distToAim) * 500.0f;
			aimPoint.setPosition(ballScreenPosition + toAim);
		}

		if (distToAim < 20.0f && distToAim > 0)
		{
			toAim = (toAim / distToAim) * 20.0f;
			aimPoint.setPosition(ballScreenPosition + toAim);
		}
	}

	bool isMousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);

	if (isMousePressed && !wasMousePressed && !ballReference->isBallMoving())
	{
		switch (currentShotState)
		{
		case PUTT_IDLE:
			currentShotState = PUTT_SELECTING_POWER;
			isPowerBarMoving = true;
			break;

		case PUTT_SELECTING_POWER:
			lockPuttPower();
			currentShotState = PUTT_SELECTING_ACCURACY;
			break;

		case PUTT_SELECTING_ACCURACY:
			lockPuttAccuracy();
			executePutt();
			break;
		}
	}

	wasMousePressed = isMousePressed;
}

void Putting::updatePuttingPowerBar(sf::Time t_deltaTime)
{
	if (!isPowerBarMoving) return;

	powerSelectLine.move(powerBarDirection * powerBarSpeed * t_deltaTime.asSeconds());

	float lineY = powerSelectLine.getPosition().y;
	float top = powerBar.getPosition().y;
	float bottom = top + powerBarHeight;

	if (lineY <= top)
	{
		powerBarDirection.y = 1;
	}
	else if (lineY >= bottom)
	{
		powerBarDirection.y = -1;
	}
}

void Putting::lockPuttPower()
{
	isPowerBarMoving = false;

	float powerBarTop = powerBar.getPosition().y;
	float lineY = powerSelectLine.getPosition().y;

	puttPower = 1.0f - (lineY - powerBarTop) / powerBarHeight;
	puttPower = std::clamp(puttPower, 0.0f, 1.0f);

	float indicatorHeight = puttPower * powerBarHeight;
	powerIndicator.setSize(sf::Vector2f(50, indicatorHeight));
	powerIndicator.setPosition(sf::Vector2f(1820, POWER_BAR_BOTTOM_Y - indicatorHeight));
	
	if (puttPower > 0.8f)
	{
		powerIndicator.setFillColor(INDICATOR_COLOUR_HIGH_POWER);
	}
	else if (puttPower > 0.5f)
	{
		powerIndicator.setFillColor(INDICATOR_COLOUR_MID_POWER);
	}
	else
	{
		powerIndicator.setFillColor(INDICATOR_COLOUR_LOW_POWER);
	}

	powerSelectLine.setPosition(sf::Vector2f(POWER_SELECT_LINE_X, POWER_BAR_TOP_Y));
	powerBarDirection = { 0, 1 };
	isPowerBarMoving = true;
}

void Putting::lockPuttAccuracy()
{
	isPowerBarMoving = false;

	float lineY = powerSelectLine.getPosition().y;
	float perfectZoneTop = perfectPuttZone.getPosition().y;
	float perfectZoneBottom = perfectZoneTop + perfectPuttZone.getSize().y;

	if (lineY >= perfectZoneTop && lineY <= perfectZoneBottom)
	{
		puttCurve = 0.0f;
	}
	else if (lineY < perfectZoneTop)
	{
		float missDistance = perfectZoneTop - lineY;
		float maxMissDistance = perfectZoneTop - powerBar.getPosition().y;
		puttCurve = std::min(missDistance / maxMissDistance, 1.0f);
	}
	else
	{
		float missDistance = lineY - perfectZoneBottom;
		float maxMissDistance = POWER_BAR_BOTTOM_Y - perfectZoneBottom;
		puttCurve = std::min(missDistance / maxMissDistance, 1.0f);
	}
}

void Putting::executePutt()
{
	(*shotCounter)++;
	const float MAXIMUM_CURVE_OFFSET = 100.0f;
	sf::Vector2f targetOnScreen = aimPoint.getPosition();

	if (puttCurve != 0.0f)
	{
		float offset = puttCurve * MAXIMUM_CURVE_OFFSET * puttPower;
		targetOnScreen.x += offset;
	}

	sf::Vector2f screenOffset = targetOnScreen - ballScreenPosition;
	sf::Vector2f worldOffset = screenOffset / viewScale;
	sf::Vector2f worldTarget = ballWorldPosition + worldOffset;

	ballReference->startShot(worldTarget, puttPower, puttingPhysics);

	currentShotState = PUTT_EXECUTING;
}

void Putting::updateBallOnGreen(sf::Time t_deltaTime)
{
	if (!ballReference) return;

	ballReference->updateBall(t_deltaTime);

	sf::Vector2f currentWorldPos = ballReference->getPosition();

	if (ballReference->isBallMoving())
	{
		sf::Vector2f worldOffset = currentWorldPos - ballWorldPosition;
		ballScreenPosition = sf::Vector2f(960, 540) + (worldOffset * viewScale);
	}

	if (ballReference->isBallMoving())
	{
		sf::Vector2f worldOffset = currentWorldPos - ballWorldPosition;
		ballScreenPosition = sf::Vector2f(960, 540) + (worldOffset * viewScale);

		if (isBallInHole())
		{
			ballReference->stopBallAtPosition(holeWorldPosition);
			currentShotState = PUTT_IDLE;
			isPowerBarMoving = false;
			return;
		}
	}

	if (!ballReference->isBallMoving())
	{
		ballWorldPosition = currentWorldPos;

		if (isBallInHole())
		{
			currentShotState = PUTT_IDLE;
			isPowerBarMoving = false;
			ballReference->stopBallAtPosition(holeWorldPosition);
			return;
		}

		ballScreenPosition = sf::Vector2f(960, 540);

		sf::Vector2f holeWorldOffset = holeWorldPosition - ballWorldPosition;
		holeScreenPosition = sf::Vector2f(960, 540) + (holeWorldOffset * viewScale);
		hole.setPosition(holeScreenPosition);
		aimPoint.setPosition(holeScreenPosition);

		resetPuttPowerBar();
	}
}

void Putting::resetPuttPowerBar()
{
	currentShotState = PUTT_IDLE;
	isPowerBarMoving = false;
	powerSelectLine.setPosition(sf::Vector2f(POWER_SELECT_LINE_X, POWER_SELECT_LINE_START_Y));
	powerBarDirection = { 0, -1 };
	powerIndicator.setSize(sf::Vector2f(50, 0));
	puttPower = 0.0f;
	puttAccuracy = 1.0f;
	puttCurve = 0.0f;
}

void Putting::exitPuttingMode()
{
	ballReference = nullptr;
}

bool Putting::isPuttComplete()
{
	return ballReference && !ballReference->isBallMoving() && currentShotState == PUTT_IDLE;
}

bool Putting::isBallInHole()
{
	if (!ballReference) return false;

	sf::Vector2f ballPos = ballReference->getPosition();
	sf::Vector2f holeDiff = ballPos - holeWorldPosition;
	float distance = std::sqrt(holeDiff.x * holeDiff.x + holeDiff.y * holeDiff.y);
	float holeRadiusWorldSpace = hole.getRadius() / viewScale;
	return distance <= holeRadiusWorldSpace;
}

void Putting::updatePutting(sf::Time t_deltaTime)
{
	if (!ballReference) return;

	handleInput(t_deltaTime);
	updatePuttingPowerBar(t_deltaTime);

	if (currentShotState == PUTT_EXECUTING)
	{
		updateBallOnGreen(t_deltaTime);
	}
}




