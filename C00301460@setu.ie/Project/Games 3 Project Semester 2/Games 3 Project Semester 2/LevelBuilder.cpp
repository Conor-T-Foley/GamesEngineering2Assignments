#include "LevelBuilder.h"

LevelBuilder::LevelBuilder() :
	UIFont("ASSETS\\FONTS\\Jersey20-Regular.ttf"),
	currentSelectionText(UIFont),
	instructionsText(UIFont),
	instructionsText2(UIFont)
{
	levelBackground.setSize(sf::Vector2f(1920.0f, 1080.0f));
	levelBackground.setFillColor(sf::Color(27, 196, 47, 255));

	teeBox.setSize(TEEBOX_SIZE);
	teeBox.setOrigin(teeBox.getGeometricCenter());
	teeBox.setFillColor(TEEBOX_COLOUR);
	teeBox.setOutlineColor(sf::Color::Black);
	teeBox.setOutlineThickness(1.0f);

	green.setRadius(GREEN_RADIUS);
	green.setOrigin(sf::Vector2f(GREEN_RADIUS, GREEN_RADIUS));
	green.setFillColor(GREEN_COLOUR);
	green.setOutlineColor(sf::Color::Black);
	green.setOutlineThickness(1.0f);

	hole.setRadius(HOLE_RADIUS);
	hole.setOrigin(sf::Vector2f(HOLE_RADIUS, HOLE_RADIUS));
	hole.setFillColor(HOLE_COLOUR);
	hole.setOutlineColor(sf::Color::White);
	hole.setOutlineThickness(1.0f);

	UIBox.setSize(sf::Vector2f(450.0f, 120.0f));
	UIBox.setPosition(sf::Vector2f(10.0f, 10.0f));
	UIBox.setFillColor(sf::Color(0, 0, 0, 160));
	UIBox.setOutlineColor(sf::Color(255, 255, 255, 80));
	UIBox.setOutlineThickness(1.0f);

	currentSelectionText.setFillColor(sf::Color::White);
	currentSelectionText.setOutlineColor(sf::Color::Black);
	currentSelectionText.setOutlineThickness(1.0f);
	currentSelectionText.setPosition(sf::Vector2f(18.0f, 10.0f));

	instructionsText.setFillColor(sf::Color::White);
	instructionsText.setOutlineColor(sf::Color::Black);
	instructionsText.setOutlineThickness(1.0f);
	instructionsText.setPosition(sf::Vector2f(18.0f, 50.0f));
	instructionsText.setString("Use numbers 1-7 to change elements!");

	instructionsText2.setFillColor(sf::Color::White);
	instructionsText2.setOutlineColor(sf::Color::Black);
	instructionsText2.setOutlineThickness(1.0f);
	instructionsText2.setPosition(sf::Vector2f(18.0f, 90.0f));
	instructionsText2.setString("Press S to save level layout!");
	updateUI();
}

void LevelBuilder::renderLevelBuilder(sf::RenderWindow& t_gameWindow)
{
	t_gameWindow.draw(levelBackground);
	if (levelHasFairway)
	{
		for (auto& fairway : fairways)
		{
			t_gameWindow.draw(fairway.fairwayShape);
		}
	}
	if (levelHasTree)
	{
		for (auto& tree : trees)
		{
			t_gameWindow.draw(tree.treePlaceholder);
		}
	}
	if (levelHasWaterHazard)
	{
		for (auto& water : waterHazards)
		{
			t_gameWindow.draw(water.waterShape);
		}
	}
	if (levelHasBunker)
	{
		for (auto& bunker : bunkers)
		{
			t_gameWindow.draw(bunker.bunkerShape);
		}
	}
	if (levelHasTeeBox)
	{
		t_gameWindow.draw(teeBox);
	}
	if (levelHasGreen)
	{
		t_gameWindow.draw(green);
	}
	if (levelHasHole)
	{
		t_gameWindow.draw(hole);
	}
	t_gameWindow.draw(UIBox);
	t_gameWindow.draw(currentSelectionText);
	t_gameWindow.draw(instructionsText);
	t_gameWindow.draw(instructionsText2);
	
}

void LevelBuilder::processEvents(const sf::Event& t_event, sf::RenderWindow& t_gameWindow)
{
	if (t_event.is<sf::Event::MouseButtonPressed>())
	{
		sf::Vector2f mousePositon = t_gameWindow.mapPixelToCoords(sf::Mouse::getPosition(t_gameWindow));

		const sf::Event::MouseButtonPressed* mousePress = t_event.getIf<sf::Event::MouseButtonPressed>();

		if (mousePress->button == sf::Mouse::Button::Left)
		{
			handleMouseClicks(mousePositon);
		}
		else if (mousePress->button == sf::Mouse::Button::Right)
		{
			handleMouseRightCicks(mousePositon);
		}
	}
	if (t_event.is<sf::Event::MouseButtonReleased>())
	{
		handleMouseRelease();
	}
	if (const sf::Event::KeyPressed* keypress = t_event.getIf<sf::Event::KeyPressed>())
	{
		if (keypress->code == sf::Keyboard::Key::Num1)
		{
			currentSelected = LevelElement::TeeBox;
		}
		if (keypress->code == sf::Keyboard::Key::Num2)
		{
			currentSelected = LevelElement::Green;
		}
		if (keypress->code == sf::Keyboard::Key::Num3)
		{
			currentSelected = LevelElement::Hole;
		}
		if (keypress->code == sf::Keyboard::Key::Num4)
		{
			currentSelected = LevelElement::Bunker;
		}
		if (keypress->code == sf::Keyboard::Key::Num5)
		{
			currentSelected = LevelElement::WaterHazard;
		}
		if (keypress->code == sf::Keyboard::Key::Num6)
		{
			currentSelected = LevelElement::Fairway;
		}
		if (keypress->code == sf::Keyboard::Key::Num7)
		{
			currentSelected = LevelElement::Tree;
		}
		if (keypress->code == sf::Keyboard::Key::S)
		{
			saveToYamlFile("ASSETS\\LEVELS\\level" +  std::to_string(levelCount + 1) + ".yaml");
		}
	}
	if (isDraggingElement)
	{
		const sf::Event::KeyPressed* keypress = t_event.getIf<sf::Event::KeyPressed>();
		if (keypress)
		{
			if (keypress->code == sf::Keyboard::Key::Up)
			{
				scaleShape(*draggedShape, 0.0f, 0.1f);
			}
			else if (keypress->code == sf::Keyboard::Key::Down)
			{
				scaleShape(*draggedShape, 0.0f, -0.1f);
			}
			else if (keypress->code == sf::Keyboard::Key::Left)
			{
				scaleShape(*draggedShape, -0.1f, 0.0f);
			}
			else if (keypress->code == sf::Keyboard::Key::Right)
			{
				scaleShape(*draggedShape, 0.1f, 0.0f);
			}
			else if (keypress->code == sf::Keyboard::Key::Comma)
			{
				rotateShape(*draggedShape, -1.0f);
			}
			else if (keypress->code == sf::Keyboard::Key::Period)
			{
				rotateShape(*draggedShape, 1.0f);
			}
		}
	}
}

void LevelBuilder::handleMouseClicks(sf::Vector2f t_mousePosition)
{
	if (levelHasTeeBox && teeBox.getGlobalBounds().contains(t_mousePosition))
	{
		isDraggingElement = true;
		dragAndMoveTarget = LevelElement::TeeBox;
		draggedShape = &teeBox;
		return;
	}
	if (levelHasGreen && green.getGlobalBounds().contains(t_mousePosition))
	{
		isDraggingElement = true;
		dragAndMoveTarget = LevelElement::Green;
		draggedShape = &green;
		return;
	}
	if (levelHasHole && hole.getGlobalBounds().contains(t_mousePosition))
	{
		isDraggingElement = true;
		dragAndMoveTarget = LevelElement::Hole;
		draggedShape = &hole;
		return;
	}
	for (auto& bunker : bunkers)
	{
		if (bunker.bunkerShape.getGlobalBounds().contains(t_mousePosition))
		{
			isDraggingElement = true;
			dragAndMoveTarget = LevelElement::Bunker;
			draggedShape = &bunker.bunkerShape;
			return;
		}
	}
	for (auto& water : waterHazards)
	{
		if (water.waterShape.getGlobalBounds().contains(t_mousePosition))
		{
			isDraggingElement = true;
			dragAndMoveTarget = LevelElement::WaterHazard;
			draggedShape = &water.waterShape;
			return;
		}
	}
	for (auto& fairway : fairways)
	{
		if (fairway.fairwayShape.getGlobalBounds().contains(t_mousePosition))
		{
			isDraggingElement = true;
			dragAndMoveTarget = LevelElement::Fairway;
			draggedShape = &fairway.fairwayShape;
			return;
		}
	}
	for (int i = 0; i < trees.size(); i++)
	{
		if (trees[i].treePlaceholder.getGlobalBounds().contains(t_mousePosition))
		{
			isDraggingElement = true;
			dragAndMoveTarget = LevelElement::Tree;
			draggedShape = &trees[i].treePlaceholder;
			return;
		}
	}

	

	if (currentSelected == LevelElement::TeeBox)
	{
		teeBox.setPosition(t_mousePosition);
		levelHasTeeBox = true;
	}
	else if (currentSelected == LevelElement::Green)
	{
		green.setPosition(t_mousePosition);
		levelHasGreen = true;
	}
	else if (currentSelected == LevelElement::Hole)
	{
		hole.setPosition(t_mousePosition);
		levelHasHole = true;
	}
	else if (currentSelected == LevelElement::WaterHazard)
	{
		WaterHazard w;
		w.waterShape.setRadius(WATER_HAZARD_RADIUS);
		w.waterShape.setOrigin(sf::Vector2f(WATER_HAZARD_RADIUS, WATER_HAZARD_RADIUS));
		w.waterShape.setFillColor(WATER_COLOUR);
		w.waterShape.setOutlineColor(sf::Color::Black);
		w.waterShape.setOutlineThickness(1.0f);
		w.waterShape.setPosition(t_mousePosition);
		waterHazards.push_back(w);
		levelHasWaterHazard = true;
	}
	else if (currentSelected == LevelElement::Fairway)
	{
		Fairway f;
		f.fairwayShape.setSize(FAIRWAY_SIZE);
		f.fairwayShape.setOrigin(f.fairwayShape.getGeometricCenter());
		f.fairwayShape.setFillColor(FAIRWAY_COLOUR);
		f.fairwayShape.setOutlineColor(sf::Color::Black);
		f.fairwayShape.setOutlineThickness(1.0f);
		f.fairwayShape.setPosition(t_mousePosition);
		fairways.push_back(f);
		levelHasFairway = true;
	}
	else if (currentSelected == LevelElement::Bunker)
	{
		Bunker b;
		b.bunkerShape.setRadius(BUNKER_RADIUS);
		b.bunkerShape.setOrigin(sf::Vector2f(BUNKER_RADIUS, BUNKER_RADIUS));
		b.bunkerShape.setFillColor(BUNKER_COLOUR);
		b.bunkerShape.setOutlineColor(sf::Color::Black);
		b.bunkerShape.setOutlineThickness(1.0f);
		b.bunkerShape.setPosition(t_mousePosition);
		bunkers.push_back(b);
		levelHasBunker = true;
	}
	else if (currentSelected == LevelElement::Tree)
	{
		Tree t;
		t.treePlaceholder.setSize(TREE_SIZE);
		t.treePlaceholder.setOrigin(t.treePlaceholder.getGeometricCenter());
		t.treePlaceholder.setFillColor(TREE_COLOUR);
		t.treePlaceholder.setOutlineColor(sf::Color::Black);
		t.treePlaceholder.setOutlineThickness(1.0f);
		t.treePlaceholder.setPosition(t_mousePosition);
		trees.push_back(t);
		levelHasTree = true;
	}
}

void LevelBuilder::handleMouseRelease()
{
	isDraggingElement = false;
	draggedShape = nullptr;
}

void LevelBuilder::handleMouseRightCicks(sf::Vector2f t_mousePosition)
{
	if (levelHasTeeBox && teeBox.getGlobalBounds().contains(t_mousePosition))
	{
		levelHasTeeBox = false;
		return;
	}
	if (levelHasGreen && green.getGlobalBounds().contains(t_mousePosition))
	{
		levelHasGreen = false;
		return;
	}
	if (levelHasHole && hole.getGlobalBounds().contains(t_mousePosition))
	{
		levelHasHole = false;
		return;
	}
	for (auto it = bunkers.begin(); it != bunkers.end(); it++)
	{
		if (it->bunkerShape.getGlobalBounds().contains(t_mousePosition))
		{
			bunkers.erase(it);
			if (bunkers.empty())
			{
				levelHasBunker = false;
			}
			return;
		}
	}
	for (auto it = waterHazards.begin(); it != waterHazards.end(); it++)
	{
		if (it->waterShape.getGlobalBounds().contains(t_mousePosition))
		{
			waterHazards.erase(it);
			if (waterHazards.empty())
			{
				levelHasWaterHazard = false;
			}
			return;
		}
	}
	for (auto it = fairways.begin(); it != fairways.end(); it++)
	{
		if (it->fairwayShape.getGlobalBounds().contains(t_mousePosition))
		{
			fairways.erase(it);
			if (fairways.empty())
			{
				levelHasFairway = false;
			}
			return;
		}
	}
	for (auto it = trees.begin(); it != trees.end(); it++)
	{
		if (it->treePlaceholder.getGlobalBounds().contains(t_mousePosition))
		{
			trees.erase(it);
			if (trees.empty())
			{
				levelHasTree = false;
			}
			return;
		}
	}
}

void LevelBuilder::updateLevelBiulder(sf::RenderWindow& t_gameWindow)
{
	updateUI();

	if (isDraggingElement)
	{
		sf::Vector2f mousePosition = t_gameWindow.mapPixelToCoords(sf::Mouse::getPosition(t_gameWindow));

		if (dragAndMoveTarget == LevelElement::TeeBox)
		{
			teeBox.setPosition(mousePosition);
		}
		else if (dragAndMoveTarget == LevelElement::Green)
		{
			green.setPosition(mousePosition);
		}
		else if (dragAndMoveTarget == LevelElement::Hole)
		{
			hole.setPosition(mousePosition);
		}
		else if (dragAndMoveTarget == LevelElement::Bunker)
		{
			draggedShape->setPosition(mousePosition);
		}
		else if (dragAndMoveTarget == LevelElement::WaterHazard)
		{
			draggedShape->setPosition(mousePosition);
		}
		else if (dragAndMoveTarget == LevelElement::Fairway)
		{
			draggedShape->setPosition(mousePosition);
		}
		else if (dragAndMoveTarget == LevelElement::Tree)
		{
			draggedShape->setPosition(mousePosition);
		}
	}
}

void LevelBuilder::scaleShape(sf::Shape& t_shape, float t_scaleAmmountX, float t_scaleAmmountY)
{
	sf::Vector2f currentScale = t_shape.getScale();
	t_shape.setScale(currentScale + sf::Vector2f(t_scaleAmmountX, t_scaleAmmountY));
}

void LevelBuilder::rotateShape(sf::Shape& t_shape, float t_rotationAmmount)
{
	sf::Angle currentRotation = t_shape.getRotation();
	t_shape.setRotation(currentRotation + sf::degrees(t_rotationAmmount));
}

void LevelBuilder::saveToYamlFile(const std::string& t_filePath)
{
	std::ofstream newLevelFile(t_filePath);
	if (!newLevelFile.is_open())
	{
		return;
	}

	//-- Hole --//
	if (levelHasHole)
	{
		sf::Vector2f holePosition = hole.getPosition();
		newLevelFile << "hole:\n";
		newLevelFile << "  position:\n";
		newLevelFile << "    - " << holePosition.x << "\n";
		newLevelFile << "    - " << holePosition.y << "\n";
		newLevelFile << "  radius: " << hole.getRadius() << "\n";
		newLevelFile << "\n";
	}

	//-- Green --//
	if (levelHasGreen)
	{
		sf::Vector2f greenPosition = green.getPosition();
		sf::Vector2f greenScale = green.getScale();
		sf::Angle greenRotation = green.getRotation();

		newLevelFile << "green:\n";
		newLevelFile << "  position:\n";
		newLevelFile << "    - " << greenPosition.x << "\n";
		newLevelFile << "    - " << greenPosition.y << "\n";
		newLevelFile << "  radius: " << green.getRadius() << "\n";
		newLevelFile << "  scale:\n";
		newLevelFile << "    - " << greenScale.x << "\n";
		newLevelFile << "    - " << greenScale.y << "\n";
		newLevelFile << "  rotation: " << greenRotation.asDegrees() << "\n";
		newLevelFile << "\n";
	}

	//-- TeeBox --//
	if (levelHasTeeBox)
	{
		sf::Vector2f teeBoxPosition = teeBox.getPosition();
		sf::Angle teeBoxRotation = teeBox.getRotation();

		newLevelFile << "teebox:\n";
		newLevelFile << "  position:\n";
		newLevelFile << "    - " << teeBoxPosition.x << "\n";
		newLevelFile << "    - " << teeBoxPosition.y << "\n";
		newLevelFile << "  rotation: " << teeBoxRotation.asDegrees() << "\n";
		newLevelFile << "\n";
	}

	//-- Trees --//
	if (levelHasTree && !trees.empty())
	{
		newLevelFile << "trees:\n";
		for (auto& tree : trees)
		{
			sf::Vector2f treePosition = tree.treePlaceholder.getPosition();
			sf::Vector2f treeScale = { 1.5f, 1.5f };

			newLevelFile << "  - position:\n";
			newLevelFile << "      - " << treePosition.x << "\n";
			newLevelFile << "      - " << treePosition.y << "\n";
			newLevelFile << "    scale:\n";
			newLevelFile << "      - " << treeScale.x << "\n";
			newLevelFile << "      - " << treeScale.y << "\n";
		}
		newLevelFile << "\n";
	}

	//-- Bunkers --//
	if (levelHasBunker && !bunkers.empty())
	{
		newLevelFile << "bunkers:\n";
		for (auto& bunker : bunkers)
		{
			sf::Vector2f bunkerPosition = bunker.bunkerShape.getPosition();
			sf::Vector2f bunkerScale = bunker.bunkerShape.getScale();
			sf::Angle bunkerRotation = bunker.bunkerShape.getRotation();

			newLevelFile << "  - position:\n";
			newLevelFile << "      - " << bunkerPosition.x << "\n";
			newLevelFile << "      - " << bunkerPosition.y << "\n";
			newLevelFile << "    scale:\n";
			newLevelFile << "      - " << bunkerScale.x << "\n";
			newLevelFile << "      - " << bunkerScale.y << "\n";
			newLevelFile << "    rotation: " << bunkerRotation.asDegrees() << "\n";
		}
		newLevelFile << "\n";
	}

	//-- Water Hazards --//
	if (levelHasWaterHazard && !waterHazards.empty())
	{
		newLevelFile << "water_hazards:\n";
		for (auto& waterHazard : waterHazards)
		{
			sf::Vector2f position = waterHazard.waterShape.getPosition();
			sf::Vector2f scale = waterHazard.waterShape.getScale();
			sf::Angle rotation = waterHazard.waterShape.getRotation();

			newLevelFile << "  - position:\n";
			newLevelFile << "      - " << position.x << "\n";
			newLevelFile << "      - " << position.y << "\n";
			newLevelFile << "    scale:\n";
			newLevelFile << "      - " << scale.x << "\n";
			newLevelFile << "      - " << scale.y << "\n";
			newLevelFile << "    rotation: " << rotation.asDegrees() << "\n";
		}
		newLevelFile << "\n";
	}

	//-- Fairways --//
	if (levelHasFairway && !fairways.empty())
	{
		newLevelFile << "fairways:\n";
		for (auto& fairway : fairways)
		{
			sf::Vector2f position = fairway.fairwayShape.getPosition();
			sf::Vector2f scale = fairway.fairwayShape.getScale();
			sf::Angle rotation = fairway.fairwayShape.getRotation();

			newLevelFile << "  - position:\n";
			newLevelFile << "      - " << position.x << "\n";
			newLevelFile << "      - " << position.y << "\n";
			newLevelFile << "    scale:\n";
			newLevelFile << "      - " << scale.x << "\n";
			newLevelFile << "      - " << scale.y << "\n";
			newLevelFile << "    rotation: " << rotation.asDegrees() << "\n";
		}
		newLevelFile << "\n";
		newLevelFile.close();
	}
}

void LevelBuilder::updateUI()
{
	std::string elementName;

	switch (currentSelected)
	{
	case LevelElement::None:
		elementName = "None";
		break;
	case LevelElement::TeeBox:
		elementName = "TeeBox";
		break;
	case LevelElement::Green:
		elementName = "Green";
		break;
	case LevelElement::Hole:
		elementName = "Hole";
		break;
	case LevelElement::Bunker:
		elementName = "Bunker";
		break;
	case LevelElement::WaterHazard:
		elementName = "Water Hazard";
		break;
	case LevelElement::Fairway:
		elementName = "Fairway";
		break;
	case LevelElement::Tree:
		elementName = "Tree";
		break;
	default:
		break;
	}
	currentSelectionText.setString("Now placing: " + elementName);
}
