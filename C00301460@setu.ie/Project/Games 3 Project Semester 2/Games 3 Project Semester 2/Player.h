#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Ball.h"
#include <iostream>
#include <map>

enum Club {
	DRIVER,
	IRON,
	WEDGE,
	PUTTER
};

enum ShotState {
	SHOT_IDLE,
	SHOT_SELECTING_POWER,
	SHOT_SELECTING_ACCURACY,
	SHOT_EXECUTE
};

struct ClubData
{
	float maxDistance = 0.0f;
	float minDistance = 0.0f;
	float powerBarSpeed = 0.0f;
	float maxCurveOffset = 0.0f;
	float ballScale = 0.0f;
	BallPhysics clubPhysics;
	sf::Vector2f perfectShotZoneSize;
	std::string clubName;
};


class Player
{
private:
	//-- Aim Point --//
	sf::CircleShape aimPoint;
	sf::Vector2f holePosition;

	const float AIM_POINT_RADIUS = 10.0f;
	const float AIM_POINT_MOVE_SPEED = 10.0f;
	const float AIM_POINT_OUTLINE_THICKENSS = 2.0f;

	//-- Power Bar --//
	sf::RectangleShape powerBar;
	sf::RectangleShape powerSelectLine;
	sf::RectangleShape powerIndicator;
	sf::RectangleShape perfectShotZone;

	bool isPowerBarMoving = false;
	sf::Vector2f powerBarDirection = { 0,-1 };
	float powerBarSpeed = 100.0f;
	bool isPowerSelected = false;

	const float POWER_BAR_WIDTH = 70.0f;
	const float POWER_BAR_HEIGHT = 350.0f;
	const sf::Vector2f POWER_BAR_POSITION = { 300.0f,700.0f };
	const float POWER_BAR_Y = 700.0f;
	const float POWER_BAR_BOTTOM_Y = 1050.0f;

	const float POWER_SELECT_LINE_X = 295;
	const float POWER_SELECT_LINE_Y = 1050;
	const float POWER_SELECT_LINE_WIDTH = 80.0f;
	const float POWER_SELECT_LINE_HEIGHT = 4.0f;

	const float POWER_INDICATOR_WIDTH = 70.0f;
	const float POWER_INDICATOR_HEIGHT = 0.0f;
	const sf::Vector2f POWER_INDICATOR_POSITION = { 300,1050 };
	const sf::Color INDICATOR_COLOUR_HIGH_POWER = { 250,0,0,100 };
	const sf::Color INDICATOR_COLOUR_MID_POWER = { 255,255,0,100 };
	const sf::Color INDICATOR_COLOUR_LOW_POWER = { 0,255,0,100 };

	const float PERFECT_SHOT_ZONE_WIDTH = 70.0f;
	const float PERFECT_SHOT_ZONE_HEIGHT = 30.0f;
	const sf::Color PERFECT_SHOT_ZONE_COLOUR = { 0,255,0,150 };
	const sf::Vector2f PERFECT_SHOT_ZONE_POSITION = { 300,875 };

	//-- Player --//
	sf::Texture playerTexture;
	sf::Sprite playerSprite;

	const sf::Vector2f PLAYER_INITIAL_POSITION = { 990,950 };
	const sf::Vector2f PLAYER_OFFSET_FROM_BALL = { 35,35 };

	//-- Ball --//
	Ball ball;

	sf::Vector2f ballPositionBeforeHit;

	//-- Clubs --//
	Club currentClub;

	std::map<Club, ClubData> clubDataMap =
	{
		// maxDistance, minDistance, powerBarSpeed, maxCurveOffset, ballScale, ballPhysics{maxBounces, boucneDamping, rollFriction, maxBoucneHeight}, perfectShotZoneSize, name
		{ DRIVER, { 650.0f, 450.0f, 250.0f, 400.0f, 4.0f, { 2, 0.25f, 0.99f, 150.0f }, {70,20}, "Driver" }},
		{ IRON,   { 350.0f, 250.0f, 200.0f, 250.0f, 5.5f, { 3, 0.45f, 0.98f, 200.0f }, {70,30}, "Iron"}},
		{ WEDGE,  { 180.0f,  30.0f, 150.0f, 120.0f, 7.0f, { 5, 0.65f, 0.95f, 300.0f }, {70,40}, "Wedge"}},
	};


	//-- Shot --//
	ShotState currentShotState = SHOT_IDLE;

	float shotPower;
	float shotAccuracy;
	float shotCurve = 0.0f;
	int shotsOnCurrentHole = 0;

	// -- Clicks --//
	bool wasMousePressed;

	
	//-- Sounds --//
	sf::SoundBuffer driverBuffer;
	sf::SoundBuffer ironBuffer;
	sf::SoundBuffer wedgeBuffer;
	sf::Sound hitSound;

	//-- Bunker --//
	bool isInBunker = false;
	float bunkerHitDistancePenalty = 0.8f;


public:
	Player();

	void renderPlayer(sf::RenderWindow& t_gameWindow);
	void renderPlayerUI(sf::RenderWindow& t_gameWindow);
	void updatePlayer(sf::Time t_deltaTime);

	void initialPositionAimpoint(sf::Vector2f t_holePosition);

	void changeClubs();

	float getMaxClubDistance();
	float getMinClubDistance();

	void clampMaxDistance();
	void clampMinDistance();

	void positionPlayerAtBall();

	void lockPower();
	void lockAccuracy();
	void executeShot();
	void updatePowerBar(sf::Time t_deltaTime);
	void resetPowerBar();

	void handleClicks();

	sf::Vector2f getBallPositon();
	bool isTheBallMoving();
	Ball* getBall();

	std::string getClubName(); 
	int getShotsOnCurrentHole();
	void resetShotsOnCurrentHole();
	void addPenaltyShot();

	void stopTheBallAtPosition(sf::Vector2f t_position);

	void playHitSound();

	void setPowerbarSpeed();

	void setPerfectShotZoneSize();

	void setBallScale();

	void setInBunker(bool t_isInBunker);

	int* getShotCounterReference();

	ShotState getCurrentShotState();

	void placeBallAtPosition(sf::Vector2f t_position);

	void setHolePosition(sf::Vector2f t_holePosition);
};

