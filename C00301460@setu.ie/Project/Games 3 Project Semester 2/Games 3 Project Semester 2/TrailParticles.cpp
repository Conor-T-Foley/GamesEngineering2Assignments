#include "TrailParticles.h"


const sf::Color TrailParticles::trailColour = { 255,255,255,255 };

TrailParticles::TrailParticles()
{
}

void TrailParticles::updateTrailParticles(sf::Time t_deltaTime, sf::Vector2f t_ballPosition, bool t_isBallMoving)
{
	float dt = t_deltaTime.asSeconds();

	if (t_isBallMoving)
	{
		spawnTimer += dt;

		float dx = t_ballPosition.x - lastPosition.x;
		float dy = t_ballPosition.y - lastPosition.y;
		float distanceMoved = std::sqrt(dx * dx + dy * dy);

		if (spawnTimer >= spawnInteral && (!hasLastPosition || distanceMoved >= minSpawnDistance))
		{
			spawnTimer = 0.0f;

			TrailParticle p;
			p.particleShape.setRadius(startingRadius);
			p.particleShape.setOrigin(sf::Vector2f(startingRadius, startingRadius));
			p.particleShape.setPosition(t_ballPosition + TRAIL_OFFSET_FROM_BALL);

			p.particleShape.setFillColor(trailColour);
			p.maxLifetime = maxLifetime + randomFloatForTrail(-0.05, 0.05f);
			p.lifetime = maxLifetime;

			particles.push_back(p);
			hasLastPosition = true;
			lastPosition = t_ballPosition;
		}
		
	}
	else
	{
		hasLastPosition = false;
		spawnTimer = 0.0f;
	}

	for (TrailParticle& p : particles)
	{
		if (p.lifetime <= 0.0f) continue;

		p.lifetime -= dt;
		float particleAge = std::max(0.0f, p.lifetime / p.maxLifetime);

		float radius = endRadius + (startingRadius - endRadius) * particleAge;
		p.particleShape.setRadius(radius);
		p.particleShape.setOrigin(sf::Vector2f(radius, radius));

		sf::Color white(255, 255, 255, static_cast<uint8_t>(particleAge * 225.0f));
		p.particleShape.setFillColor(white);
	}

	particles.erase(
		std::remove_if(particles.begin(), particles.end(),
			[](const TrailParticle& p) {return p.lifetime <= 0.0f; }),
		particles.end());
}

void TrailParticles::renderTrail(sf::RenderWindow& t_gameWindow)
{
	for (TrailParticle& p : particles)
	{
		t_gameWindow.draw(p.particleShape);
	}
}

float TrailParticles::randomFloatForTrail(float t_min, float t_max)
{
	return t_min + static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) * (t_max - t_min);
}

