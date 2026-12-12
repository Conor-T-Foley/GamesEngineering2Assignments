#include "SandParticles.h"
#include "WaterParticles.h"

const sf::Color SandParticles::sandColours[4] =
{
	sf::Color(210,180,90,255),
	sf::Color(230,200,120,255),
	sf::Color(171,118,12,255),
	sf::Color(240,220,150,255)
};

SandParticles::SandParticles()
{

}


void SandParticles::emitParticles(sf::Vector2f t_position)
{
	particles.clear();

	for (int i = 0; i < particleCount; i++)
	{
		SandPatricle p;

		float radius = randomFLoat(minRadius, maxRadius);
		p.particleShape.setRadius(radius);
		p.particleShape.setOrigin(sf::Vector2f(radius, radius));
		p.particleShape.setPosition(t_position);

		int colourArrayIndex = std::rand() % 4;
		p.particleShape.setFillColor(sandColours[colourArrayIndex]);

		float angleDegrees = randomFLoat(-180.0f, 0.0f);
		float andgleRadians = angleDegrees * 3.1416 / 180.0f;
		float speed = randomFLoat(minSpeed, maxSpeed);

		p.velocity = sf::Vector2f(std::cos(andgleRadians) * speed, std::sin(andgleRadians) * speed);
		p.maxLifetime = randomFLoat(maxLifetime * 0.5f, maxLifetime);
		p.lifetime = p.maxLifetime;

		particles.push_back(p);

	}
}

void SandParticles::updateSandParticles(sf::Time t_deltaTime)
{
	float dt = t_deltaTime.asSeconds();

	for (SandPatricle& p : particles)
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
			[](const SandPatricle& p) {return p.lifetime <= 0.0f; }),
		particles.end());
}

void SandParticles::renderParticles(sf::RenderWindow& t_gameWindow)
{
	for (SandPatricle& p : particles)
	{
		t_gameWindow.draw(p.particleShape);
	}
}

float SandParticles::randomFLoat(float t_min, float t_max)
{
	return t_min + static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) * (t_max - t_min);
}

