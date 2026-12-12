#include "WaterParticles.h"

const sf::Color WaterParticles::waterColours[4] =
{
	sf::Color(100,180,255,255),
	sf::Color(60,  140, 230, 255),
	sf::Color(200, 230, 255, 255),
	sf::Color(80,  160, 240, 255)
};

WaterParticles::WaterParticles()
{

}

void WaterParticles::emitWaterParticles(sf::Vector2f t_position)
{
	particles.clear();

	for (int i = 0; i < particleCount; i++)
	{
		WaterParticle p;

		float radius = randomFloat(minRadius, maxRadius);
		p.particleShape.setRadius(radius);
		p.particleShape.setOrigin(sf::Vector2f(radius, radius));
		p.particleShape.setPosition(t_position);

		int colourIndex = std::rand() % 4;
		p.particleShape.setFillColor(waterColours[colourIndex]);

		float angleDegrees = randomFloat(-180.0f, -0.0f);
		float angleRadians = angleDegrees * 3.1416f / 180.0f;
		float speed = randomFloat(minSpeed, maxSpeed);

		p.velocity = sf::Vector2f(std::cos(angleRadians) * speed, std::sin(angleRadians) * speed);
		p.maxLifetime = randomFloat(maxLifetime * 0.5f, maxLifetime);
		p.lifetime = p.maxLifetime;

		particles.push_back(p);
	}
}

void WaterParticles::updateWaterParticles(sf::Time t_deltaTime)
{
	float dt = t_deltaTime.asSeconds();

	for (WaterParticle& p : particles)
	{
		if (p.lifetime <= 0.0f) continue;

		p.lifetime -= dt;

		p.velocity.y += gravity * dt;

		p.particleShape.move(p.velocity * dt);

		float alpha = std::max(0.0f, p.lifetime / p.maxLifetime);
		sf::Color col = p.particleShape.getFillColor();
		col.a = static_cast<uint8_t>(alpha * 255.0f);
		p.particleShape.setFillColor(col);

		float newRadius = std::max(0.3f, (minRadius + (maxRadius - minRadius) * 0.5f) * alpha);
		p.particleShape.setRadius(newRadius);
		p.particleShape.setOrigin(sf::Vector2f(newRadius, newRadius));
	}

	particles.erase(
		std::remove_if(particles.begin(), particles.end(),
			[](const WaterParticle& p) { return p.lifetime <= 0.0f; }),
		particles.end());
}

void WaterParticles::renderWaterParticles(sf::RenderWindow& t_gameWindow)
{
	for (WaterParticle& p : particles)
	{
		t_gameWindow.draw(p.particleShape);
	}
}

float WaterParticles::randomFloat(float t_min, float t_max)
{
	return t_min + static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) * (t_max - t_min);
}

