#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdlib>

struct SandPatricle
{
	sf::CircleShape particleShape;
	sf::Vector2f velocity;
	float lifetime;
	float maxLifetime;
};

class SandParticles
{
public:
	SandParticles();

	void emitParticles(sf::Vector2f t_position);

	void updateSandParticles(sf::Time t_deltaTime);

	void renderParticles(sf::RenderWindow& t_gameWindow);

private:
	std::vector<SandPatricle> particles;

	int particleCount = 40;
	float maxLifetime = 1.0f;
	float minSpeed = 40.0f;
	float maxSpeed = 120.0f;
	float gravity = 180.0f;
	float minRadius = 1.5f;
	float maxRadius = 4.0f;

	static const sf::Color sandColours[4];

	float randomFLoat(float t_min, float t_max);
};

