#pragma once
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <vector>

struct WaterParticle
{
	sf::CircleShape particleShape;
	sf::Vector2f velocity;
	float lifetime;
	float maxLifetime;
};

class WaterParticles
{
public:
	WaterParticles();

	void emitWaterParticles(sf::Vector2f t_position);

	void updateWaterParticles(sf::Time t_deltaTime);

	void renderWaterParticles(sf::RenderWindow& t_gameWindow);

private:

	std::vector<WaterParticle> particles;

	int particleCount = 50;
	float maxLifetime = 1.0f;
	float minSpeed = 40.0f;
	float maxSpeed = 180.0f;
	float gravity = 180.0f;
	float minRadius = 1.5f;
	float maxRadius = 4.0f;

	static const sf::Color waterColours[4];

	float randomFloat(float t_min, float t_max);
};

