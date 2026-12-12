#include "Level.h"
#include <cmath>

Level::Level() :
	treeTexture("ASSETS\\IMAGES\\tree.png"),
	roughTexture("ASSETS\\IMAGES\\rough.png"),
	fairwayTexture("ASSETS\\IMAGES\\fairway.png")
{
	levelBackground.setFillColor(backgroundColour);
	levelBackground.setSize(BACKGROUND_SIZE);
	roughTexture.setRepeated(true);
	levelBackground.setTexture(&roughTexture);
	levelBackground.setTextureRect(sf::IntRect({ 0,0 }, { 1980,1080 }));
}

void Level::renderLevel(sf::RenderWindow& t_gamewindow)
{
	t_gamewindow.draw(levelBackground);
	for (auto& fairway : fairways)
	{
		t_gamewindow.draw(fairway);
	}
	for (auto& waterHazard : waterHazards)
	{
		t_gamewindow.draw(waterHazard);
	}
	t_gamewindow.draw(teeBox);
	for (auto& bunker : bunkers)
	{
		t_gamewindow.draw(bunker);
	}
	t_gamewindow.draw(green);
	t_gamewindow.draw(hole);
	for (sf::Sprite& tree : treeSprites)
	{
		t_gamewindow.draw(tree);
	}
}

void Level::renderDebug(sf::RenderWindow& t_gameWindow)
{
	for (sf::Sprite& tree : treeSprites)
	{
		sf::FloatRect treeBounds = tree.getGlobalBounds();

		sf::Vector2f crownCenter(treeBounds.position.x + treeBounds.size.x * 0.5f, treeBounds.position.y + treeBounds.size.y * TREE_CROWN_OFFSET);

		sf::CircleShape debugCircle(TREE_COLLISION_RADIUS);
		debugCircle.setOrigin(sf::Vector2f(TREE_COLLISION_RADIUS, TREE_COLLISION_RADIUS));
		debugCircle.setPosition(crownCenter);
		debugCircle.setFillColor(sf::Color(255, 0, 0, 80));
		debugCircle.setOutlineColor(sf::Color(255, 0, 0, 255));
		debugCircle.setOutlineThickness(1.0f);

		t_gameWindow.draw(debugCircle);
	}
}

bool Level::isBallOnGreen(sf::Vector2f t_ballPosition)
{
	sf::Vector2f centerOfGreen = green.getPosition();

	sf::Vector2f difference = t_ballPosition - centerOfGreen;
	float distance = std::sqrt(difference.x * difference.x + difference.y * difference.y);

	return distance <= green.getRadius();
}

sf::Vector2f Level::getHolePosition()
{
	return hole.getPosition();
}

bool Level::isPointInEllipse(sf::Vector2f t_ballPosition, sf::CircleShape& t_ellipse)
{
	float radiusX = t_ellipse.getRadius() * t_ellipse.getScale().x;
	float radiusY = t_ellipse.getRadius() * t_ellipse.getScale().y;

	sf::Vector2f center = t_ellipse.getPosition();
	sf::Vector2f positionalDifference = t_ballPosition - center;

	float normalizedDistanceSquared = (positionalDifference.x * positionalDifference.x) / (radiusX * radiusX) + (positionalDifference.y * positionalDifference.y) / (radiusY * radiusY);
	return normalizedDistanceSquared <= 1.0f;
}

bool Level::isBallInWater(sf::Vector2f t_ballPosition)
{
	for (auto& waterHazard : waterHazards)
	{
		if (isPointInEllipse(t_ballPosition, waterHazard))
		{
			return true;
		}

		return false;
	}
}

bool Level::isBallInBunker(sf::Vector2f t_ballPosition)
{
	for (auto& bunker : bunkers)
	{
		if (isPointInEllipse(t_ballPosition, bunker))
		{
			return true;
		}
	}

	return false;
}

bool Level::checkTreeCollision(sf::Vector2f t_ballPosition, sf::Vector2f& t_ballRestingPosition)
{

	for (sf::Sprite& tree : treeSprites)
	{
		sf::FloatRect treeBounds = tree.getGlobalBounds();

		sf::Vector2f treeCrownCenter = { treeBounds.position.x + treeBounds.size.x * 0.5f, treeBounds.position.y + treeBounds.size.y * 0.5f };

		sf::Vector2f positionalDifference = t_ballPosition - treeCrownCenter;
		float distance = std::sqrt(positionalDifference.x * positionalDifference.x + positionalDifference.y * positionalDifference.y);

		if (distance <= TREE_COLLISION_RADIUS)
		{
			float treeBottom = treeBounds.position.y + treeBounds.size.y;
			t_ballRestingPosition = sf::Vector2f(treeCrownCenter.x, treeBottom + OFFSET_FOR_BALL_FROM_TREE);
			return true;
		}
	}
	return false;
}

bool Level::isBallInHole(sf::Vector2f t_ballPosition)
{
	sf::Vector2f centerOfHole = hole.getPosition();
	sf::Vector2f positionalDifference = t_ballPosition - centerOfHole;
	float distance = std::sqrt(positionalDifference.x * positionalDifference.x + positionalDifference.y * positionalDifference.y);
	return distance <= BALL_IN_HOLE_RADIUS;
}

void Level::loadLevelDataFromFile(const std::string& t_filePath)
{
	Yaml::Node levelInfo;
	Yaml::Parse(levelInfo , t_filePath.c_str());

	//-- Hole --//
	hole.setFillColor(sf::Color::Black);
	hole.setRadius(levelInfo["hole"]["radius"].As<float>());
	hole.setOrigin(sf::Vector2f(hole.getRadius(), hole.getRadius()));
	hole.setPosition(sf::Vector2f(levelInfo["hole"]["position"][0].As<float>(), levelInfo["hole"]["position"][1].As<float>()));
	

	//-- Green --//
	green.setFillColor(greenColour);
	green.setRadius(levelInfo["green"]["radius"].As<float>());
	green.setOrigin(sf::Vector2f(green.getRadius(), green.getRadius()));
	green.setPosition(sf::Vector2f(levelInfo["green"]["position"][0].As<float>(),levelInfo["green"]["position"][1].As<float>()));
	

	//-- Tee Box --//
	teeBox.setFillColor(teeBoxColour);
	teeBox.setOutlineColor(sf::Color::Black);
	teeBox.setOutlineThickness(1.0f);
	teeBox.setPosition(sf::Vector2f(levelInfo["teebox"]["position"][0].As<float>(),levelInfo["teebox"]["position"][1].As<float>()));
	teeBox.setSize(sf::Vector2f(60.0f,40.0f));

	//-- Fairways --//
	fairways.clear();
	fairwayTexture.setRepeated(true);
	Yaml::Node& fairwaysNode = levelInfo["fairways"];
	for (auto it = fairwaysNode.Begin(); it != fairwaysNode.End(); it++)
	{
		Yaml::Node& fw = (*it).second;
		sf::RectangleShape fairway;
		fairway.setSize(sf::Vector2f(400.0f, 800.0f));
		fairway.setOrigin(fairway.getGeometricCenter());
		fairway.setPosition(sf::Vector2f(fw["position"][0].As<float>(), fw["position"][1].As<float>()));
		fairway.setTexture(&fairwayTexture);
		fairway.setTextureRect(sf::IntRect({ 0, 0 }, sf::Vector2i(static_cast<int>(fairway.getSize().x), static_cast<int>(fairway.getSize().y))));
		fairway.setScale(sf::Vector2f(fw["scale"][0].As<float>(), fw["scale"][1].As<float>()));
		fairway.setRotation(sf::degrees(fw["rotation"].As<float>()));
		fairways.push_back(fairway);
	}

	//-- Bunkers --//
	bunkers.clear();
	Yaml::Node& bunkersNode = levelInfo["bunkers"];
	for (auto it = bunkersNode.Begin(); it != bunkersNode.End(); it++)
	{
		Yaml::Node& bk = (*it).second;
		sf::CircleShape bunker;
		bunker.setFillColor(bunkerColour);
		bunker.setRadius(50.0f);
		bunker.setOrigin(sf::Vector2f(50.0f, 50.0f));
		bunker.setPosition(sf::Vector2f(bk["position"][0].As<float>(), bk["position"][1].As<float>()));
		bunker.setScale(sf::Vector2f(bk["scale"][0].As<float>(), bk["scale"][1].As<float>()));
		bunker.setRotation(sf::degrees(bk["rotation"].As<float>()));
		bunkers.push_back(bunker);
	}

	//-- Water Hazards --//
	waterHazards.clear();
	Yaml::Node& waterNode = levelInfo["water_hazards"];
	for (auto it = waterNode.Begin(); it != waterNode.End(); it++)
	{
		Yaml::Node& wh = (*it).second;
		sf::CircleShape waterHazard;
		waterHazard.setFillColor(waterColour);
		waterHazard.setRadius(50.0f);
		waterHazard.setOrigin(sf::Vector2f(50.0f, 50.0f));
		waterHazard.setPosition(sf::Vector2f(wh["position"][0].As<float>(), wh["position"][1].As<float>()));
		waterHazard.setScale(sf::Vector2f(wh["scale"][0].As<float>(), wh["scale"][1].As<float>()));
		waterHazard.setRotation(sf::degrees(wh["rotation"].As<float>()));
		waterHazards.push_back(waterHazard);
	}

	//-- Trees --//
	treeSprites.clear();
	Yaml::Node& trees = levelInfo["trees"];
	for (auto it = trees.Begin(); it != trees.End(); it++)
	{
		Yaml::Node& treeNode = (*it).second;
		sf::Sprite tree(treeTexture);
		tree.setPosition(sf::Vector2f(treeNode["position"][0].As<float>(),treeNode["position"][1].As<float>()));
		tree.setScale(sf::Vector2f(treeNode["scale"][0].As<float>(), treeNode["scale"][1].As<float>()));
		treeSprites.push_back(tree);
	}

	//-- Par Score --//
	parScore = levelInfo["par"].As<int>();
}

sf::Vector2f Level::getTeeBoxPosition()
{
	return teeBox.getPosition() + teeBox.getSize() / 2.0f;
}

int Level::getParScoreForLevel()
{
	return parScore;
}
