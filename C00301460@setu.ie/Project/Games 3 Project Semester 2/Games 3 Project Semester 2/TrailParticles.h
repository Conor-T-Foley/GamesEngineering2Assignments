#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

struct TrailParticle
{
	sf::CircleShape particleShape;
	float lifetime;
	float maxLifetime;
};

class TrailParticles
{
public:
	TrailParticles();

	void updateTrailParticles(sf::Time t_deltaTime, sf::Vector2f t_ballPosition, bool t_isBallMoving);

	void renderTrail(sf::RenderWindow& t_gameWindow);

	float randomFloatForTrail(float t_min, float t_max);

private:
	std::vector<TrailParticle> particles;

	sf::Vector2f lastPosition;
	bool hasLastPosition = false;

	float spawnInteral = 0.016f;
	float spawnTimer = 0.0f;
	float minSpawnDistance = 2.0f;

	float maxLifetime = 0.35f;
	float startingRadius = 2.5f;
	float endRadius = 0.5f;

	static const sf::Color trailColour;

	const sf::Vector2f TRAIL_OFFSET_FROM_BALL = { 3.0f,3.5f };

};

