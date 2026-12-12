#include "Player.h"
#include <algorithm>


Player::Player() :
	playerTexture("ASSETS\\IMAGES\\east.png"),
	playerSprite(playerTexture),
	hitSound(driverBuffer),
	driverBuffer("ASSETS\\AUDIO\\driver.wav"),
	ironBuffer("ASSETS\\AUDIO\\iron.wav"),
	wedgeBuffer("ASSETS\\AUDIO\\wedge.wav")
{
	playerSprite.setPosition(PLAYER_INITIAL_POSITION);

	aimPoint.setFillColor(sf::Color::Transparent);
	aimPoint.setOutlineThickness(AIM_POINT_OUTLINE_THICKENSS);
	aimPoint.setRadius(AIM_POINT_RADIUS);
	aimPoint.setOrigin(aimPoint.getGeometricCenter());

	//Default club is driver, will start each hole with driver and can change from there.
	currentClub = DRIVER;
	initialPositionAimpoint(holePosition);

	powerBar.setSize(sf::Vector2f(POWER_BAR_WIDTH, POWER_BAR_HEIGHT));
	powerBar.setFillColor(sf::Color::Cyan);
	powerBar.setPosition(POWER_BAR_POSITION);

	powerSelectLine.setSize(sf::Vector2f(POWER_SELECT_LINE_WIDTH, POWER_SELECT_LINE_HEIGHT));
	powerSelectLine.setFillColor(sf::Color::Red);
	powerSelectLine.setPosition(sf::Vector2f(POWER_SELECT_LINE_X, POWER_SELECT_LINE_Y));

	powerIndicator.setSize(sf::Vector2f(POWER_INDICATOR_WIDTH, POWER_INDICATOR_HEIGHT));
	powerIndicator.setFillColor(sf::Color::Cyan);
	powerIndicator.setPosition(POWER_INDICATOR_POSITION);

	perfectShotZone.setSize(sf::Vector2f(PERFECT_SHOT_ZONE_WIDTH, PERFECT_SHOT_ZONE_HEIGHT));
	perfectShotZone.setFillColor(PERFECT_SHOT_ZONE_COLOUR);
	perfectShotZone.setPosition(PERFECT_SHOT_ZONE_POSITION);



}

void Player::renderPlayer(sf::RenderWindow& t_gameWindow)
{
	if (!ball.isBallMoving())
	{
		t_gameWindow.draw(aimPoint);
	}
	ball.render(t_gameWindow);
	//t_gameWindow.draw(powerBar);
	//t_gameWindow.draw(powerIndicator);
	//t_gameWindow.draw(powerSelectLine);
	if (ball.isVisible())
	{
		t_gameWindow.draw(playerSprite);
	}
	//if (currentShotState == SHOT_SELECTING_ACCURACY)
	//{
	//	t_gameWindow.draw(perfectShotZone);
	//}
}

void Player::renderPlayerUI(sf::RenderWindow& t_gameWindow)
{
	t_gameWindow.draw(powerBar);
	t_gameWindow.draw(powerIndicator);
	t_gameWindow.draw(powerSelectLine);
	if (currentShotState == SHOT_SELECTING_ACCURACY)
	{
		t_gameWindow.draw(perfectShotZone);
	}
}

void Player::updatePlayer(sf::Time t_deltaTime)
{

	float dt = t_deltaTime.asSeconds();

	sf::Vector2f direction = { 0.0f,0.0f };

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) direction.y -= AIM_POINT_MOVE_SPEED;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) direction.y += AIM_POINT_MOVE_SPEED;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) direction.x -= AIM_POINT_MOVE_SPEED;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) direction.x += AIM_POINT_MOVE_SPEED;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R)) ball.resetBall(), resetPowerBar();
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::G)) ball.placeBallOnGreenForDebug();



	aimPoint.move(direction * AIM_POINT_MOVE_SPEED * dt);
	clampMaxDistance();
	clampMinDistance();


	bool isMousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);

	if (!ball.isBallMoving() && isMousePressed && !wasMousePressed)
	{
		handleClicks();
	}

	wasMousePressed = isMousePressed;

	updatePowerBar(t_deltaTime);

	if (currentShotState == SHOT_EXECUTE)
	{
		ball.updateBall(t_deltaTime);

		if (!ball.isBallMoving())
		{
			resetPowerBar();
		}
	}

	changeClubs();
	positionPlayerAtBall();
	setPowerbarSpeed();
	setPerfectShotZoneSize();
	setBallScale();
}

void Player::handleClicks()
{
	if (ball.isBallMoving()) return;

	switch (currentShotState)
	{
	case SHOT_IDLE:
		ball.setTarget(aimPoint.getPosition());
		currentShotState = SHOT_SELECTING_POWER;
		isPowerBarMoving = true;
		break;
	case SHOT_SELECTING_POWER:
		lockPower();
		currentShotState = SHOT_SELECTING_ACCURACY;
		break;
	case SHOT_SELECTING_ACCURACY:
		lockAccuracy();
		executeShot();
		break;
	}
}

sf::Vector2f Player::getBallPositon()
{
	return ball.getPosition();
}

bool Player::isTheBallMoving()
{
	return ball.isBallMoving();
}

Ball* Player::getBall()
{
	return &ball;
}

std::string Player::getClubName()
{
	return clubDataMap[currentClub].clubName;
}

int Player::getShotsOnCurrentHole()
{
	return shotsOnCurrentHole;
}

void Player::resetShotsOnCurrentHole()
{
	shotsOnCurrentHole = 0;
}

void Player::addPenaltyShot()
{
	shotsOnCurrentHole++;
	ball.stopBallAtPosition(ballPositionBeforeHit);
	ball.setVisible(true);
	resetPowerBar();
}

void Player::stopTheBallAtPosition(sf::Vector2f t_position)
{
	ball.stopBallAtPosition(t_position);
	resetPowerBar();
}

void Player::playHitSound()
{
	if (currentClub == DRIVER)
	{
		hitSound = sf::Sound(driverBuffer);
		hitSound.play();
	}
	else if (currentClub == IRON)
	{
		hitSound = sf::Sound(ironBuffer);
		hitSound.play();
	}
	else
	{
		hitSound = sf::Sound(wedgeBuffer);
		hitSound.play();
	}
}

void Player::setPowerbarSpeed()
{
	powerBarSpeed = clubDataMap[currentClub].powerBarSpeed;
}

void Player::setPerfectShotZoneSize()
{
	perfectShotZone.setSize(clubDataMap[currentClub].perfectShotZoneSize);
}

void Player::setBallScale()
{
	ball.setMaxScaleFromClub(clubDataMap[currentClub].ballScale);
}

void Player::setInBunker(bool t_isInBunker)
{
	isInBunker = t_isInBunker;
}

int* Player::getShotCounterReference()
{
	return &shotsOnCurrentHole;
}

ShotState Player::getCurrentShotState()
{
	return currentShotState;
}

void Player::placeBallAtPosition(sf::Vector2f t_position)
{
	ball.stopBallAtPosition(t_position);
	positionPlayerAtBall();
}

void Player::setHolePosition(sf::Vector2f t_holePosition)
{
	holePosition = t_holePosition;
}


void Player::initialPositionAimpoint(sf::Vector2f t_holePosition)
{
	sf::Vector2f ballPosition = ball.getPosition();
	sf::Vector2f toHole = t_holePosition - ballPosition;
	float length = std::sqrt(toHole.x * toHole.x + toHole.y * toHole.y);

	if (length > 0.0001f)
	{
		sf::Vector2f direction = toHole / length;
		aimPoint.setPosition(ballPosition + direction * getMaxClubDistance());
	}
	else
	{
		aimPoint.setPosition(sf::Vector2f(ballPosition.x, ballPosition.y - getMaxClubDistance()));
	}
}

void Player::changeClubs()
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num1))
	{
		currentClub = DRIVER;
		initialPositionAimpoint(holePosition);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num2))
	{
		currentClub = IRON;
		initialPositionAimpoint(holePosition);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num3))
	{
		currentClub = WEDGE;
		initialPositionAimpoint(holePosition);
	}

}

float Player::getMaxClubDistance()
{
	float hitDistance = clubDataMap[currentClub].maxDistance;
	return isInBunker ? hitDistance * bunkerHitDistancePenalty : hitDistance;
}

float Player::getMinClubDistance()
{
	return clubDataMap[currentClub].minDistance;
}

void Player::clampMaxDistance()
{
	sf::Vector2f ballPosition = ball.getPosition();
	sf::Vector2f aimPosition = aimPoint.getPosition();

	sf::Vector2f difference = aimPosition - ballPosition;
	float maxDistance = getMaxClubDistance();

	float differenceSquared = difference.x * difference.x + difference.y * difference.y;
	float maxDistanceSquared = maxDistance * maxDistance;

	if (differenceSquared > maxDistanceSquared && differenceSquared > 0.0001f)
	{
		float shotLength = std::sqrt(differenceSquared);
		sf::Vector2f direction = difference / shotLength;
		aimPoint.setPosition(ballPosition + direction * maxDistance);
	}
}

void Player::clampMinDistance()
{
	sf::Vector2f ballPosition = ball.getPosition();
	sf::Vector2f aimPosition = aimPoint.getPosition();

	sf::Vector2f difference = aimPosition - ballPosition;
	float minDistance = getMinClubDistance();

	float differenceSquared = difference.x * difference.x + difference.y * difference.y;
	float minDistanceSquared = minDistance * minDistance;

	if (differenceSquared < minDistanceSquared && differenceSquared > 0.0001f)
	{
		float shotLength = std::sqrt(differenceSquared);
		sf::Vector2f direction = difference / shotLength;
		aimPoint.setPosition(ballPosition + direction * minDistance);
	}
}

void Player::positionPlayerAtBall()
{
	sf::Vector2f ballPosition = ball.getPosition();

	if (!ball.isBallMoving())
	{
		playerSprite.setPosition(ballPosition - PLAYER_OFFSET_FROM_BALL);
	}
}

void Player::lockPower()
{
	isPowerBarMoving = false;

	float powerBarTop = powerBar.getPosition().y;
	float powerSelectLineY = powerSelectLine.getPosition().y;

	shotPower = 1.0f - (powerSelectLineY - powerBarTop) / POWER_BAR_HEIGHT;
	shotPower = std::clamp(shotPower, 0.0f, 1.0f);

	float powerIndicatorHeight = shotPower * POWER_BAR_HEIGHT;
	powerIndicator.setSize(sf::Vector2f(70, powerIndicatorHeight));
	powerIndicator.setPosition(sf::Vector2f(300, 1050 - powerIndicatorHeight));

	if (shotPower > 0.8f)
	{
		powerIndicator.setFillColor(INDICATOR_COLOUR_HIGH_POWER);
	}
	else if (shotPower > 0.5f)
	{
		powerIndicator.setFillColor(INDICATOR_COLOUR_MID_POWER);
	}
	else
	{
		powerIndicator.setFillColor(INDICATOR_COLOUR_LOW_POWER);
	}

	powerSelectLine.setPosition(sf::Vector2f(POWER_SELECT_LINE_X, POWER_BAR_POSITION.y));
	powerBarDirection = { 0,1 };
	isPowerBarMoving = true;
}

void Player::lockAccuracy()
{
	isPowerBarMoving = false;

	float powerSelectLineY = powerSelectLine.getPosition().y;
	float perfectZoneTop = perfectShotZone.getPosition().y;
	float perfectZoneBottom = perfectZoneTop + perfectShotZone.getSize().y;

	if (powerSelectLineY >= perfectZoneTop && powerSelectLineY <= perfectZoneBottom)
	{
		shotCurve = 0.0f;
	}
	else if (powerSelectLineY < perfectZoneTop)
	{
		float missDistance = perfectZoneTop - powerSelectLineY;
		float maxMissDistance = perfectZoneTop - powerBar.getPosition().y;
		shotCurve = -std::min(missDistance / maxMissDistance, 1.0f);
	}
	else
	{
		float missDistance = powerSelectLineY - perfectZoneBottom;
		float maxMissDistance = 1050.0f - perfectZoneBottom;
		shotCurve = std::min(missDistance / maxMissDistance, 1.0f);
	}

}

void Player::executeShot()
{
	ballPositionBeforeHit = ball.getPosition();
	sf::Vector2f targetPosition = aimPoint.getPosition();

	const ClubData& data = clubDataMap[currentClub];

	if (shotCurve != 0.0f)
	{
		targetPosition.x += shotCurve * data.maxCurveOffset * shotPower;
	}

	shotsOnCurrentHole++;
	ball.startShot(targetPosition, shotPower, data.clubPhysics);
	currentShotState = SHOT_EXECUTE;
	playHitSound();

}

void Player::updatePowerBar(sf::Time t_deltaTime)
{
	if (!isPowerBarMoving) return;

	powerSelectLine.move(powerBarDirection * powerBarSpeed * t_deltaTime.asSeconds());

	if (powerSelectLine.getPosition().y <= POWER_BAR_Y)
	{
		powerBarDirection.y = 1;
	}
	else if (powerSelectLine.getPosition().y >= POWER_BAR_BOTTOM_Y)
	{
		powerBarDirection.y = -1;
	}
}

void Player::resetPowerBar()
{
	currentShotState = SHOT_IDLE;
	isPowerBarMoving = false;
	powerSelectLine.setPosition(sf::Vector2f(POWER_SELECT_LINE_X, POWER_SELECT_LINE_Y));
	powerBarDirection = { 0,-1 };
	powerIndicator.setSize(sf::Vector2f(POWER_INDICATOR_WIDTH, POWER_INDICATOR_HEIGHT));
	shotPower = 0.0f;
	shotAccuracy = 1.0f;
	shotCurve = 0.0f;
}

