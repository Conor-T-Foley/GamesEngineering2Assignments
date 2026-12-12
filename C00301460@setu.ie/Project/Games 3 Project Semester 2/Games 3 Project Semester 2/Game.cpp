/// <summary>
/// author Pete Lowe May 2025
/// you need to change the above line or lose marks
/// </summary>


#include "Game.h"
#include <iostream>
#include "SandParticles.h"



/// <summary>
/// default constructor
/// setup the window properties
/// load and setup the texts
/// load and setup the images
/// load and setup the sounds
/// </summary>
Game::Game() :
	m_window{ sf::VideoMode{ sf::Vector2u{1920U, 1080U}, 32U }, "SFML Game 3.0" },
	m_DELETEexitGame{false}, //when true game will exit
	splashSound(splashBuffer),
	splashBuffer("ASSETS\\AUDIO\\splash.wav")
{
	std::srand(static_cast<unsigned int>(std::time(nullptr)));
	setupTexts(); // load font 
	setupSprites(); // load texture
	setupAudio(); // load sounds
	loadLevel(levelFilePaths[0]);
	currentState = MENU;
}

/// <summary>
/// default destructor we didn't dynamically allocate anything
/// so we don't need to free it, but mthod needs to be here
/// </summary>
Game::~Game()
{
}


/// <summary>
/// main game loop
/// update 60 times per second,
/// process update as often as possible and at least 60 times per second
/// draw as often as possible but only updates are on time
/// if updates run slow then don't render frames
/// </summary>
void Game::run()
{	
	sf::Clock clock;
	sf::Time timeSinceLastUpdate = sf::Time::Zero;
	const float fps{ 60.0f };
	sf::Time timePerFrame = sf::seconds(1.0f / fps); // 60 fps
	while (m_window.isOpen())
	{
		processEvents(); // as many as possible
		timeSinceLastUpdate += clock.restart();
		while (timeSinceLastUpdate > timePerFrame)
		{
			timeSinceLastUpdate -= timePerFrame;
			processEvents(); // at least 60 fps
			update(timePerFrame); //60 fps
		}
		render(); // as many as possible
	}
}
/// <summary>
/// handle user and system events/ input
/// get key presses/ mouse moves etc. from OS
/// and user :: Don't do game update here
/// </summary>
void Game::processEvents()
{
	
	while (const std::optional newEvent = m_window.pollEvent())
	{
		if ( newEvent->is<sf::Event::Closed>()) // close window message 
		{
			m_DELETEexitGame = true;
		}
		if (newEvent->is<sf::Event::KeyPressed>()) //user pressed a key
		{
			processKeys(newEvent);
		}
		if (currentState == BUILDING)
		{
			levelBuilder.processEvents(*newEvent, m_window);
		}
	}
}


/// <summary>
/// deal with key presses from the user
/// </summary>
/// <param name="t_event">key press event</param>
void Game::processKeys(const std::optional<sf::Event> t_event)
{
	const sf::Event::KeyPressed *newKeypress = t_event->getIf<sf::Event::KeyPressed>();
	if (sf::Keyboard::Key::Escape == newKeypress->code)
	{
		m_DELETEexitGame = true; 
	}
	if (sf::Keyboard::Key::Tab == newKeypress->code)
	{
		if (currentState == PLAYING)
		{
			camera.toggleAimingMode();
		}
	}
	if (sf::Keyboard::Key::B == newKeypress->code)
	{
		if (currentState == PLAYING)
		{
			currentState = BUILDING;
		}
		else if (currentState == BUILDING)
		{
			currentState = PLAYING;
		}
	}


}

/// <summary>
/// Check if any keys are currently pressed
/// </summary>
void Game::checkKeyboardState()
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
	{
		currentState = GAME_OVER; 
	}
}



/// <summary>
/// Update the game world
/// </summary>
/// <param name="t_deltaTime">time interval per frame</param>
void Game::update(sf::Time t_deltaTime)
{
	checkKeyboardState();

	hud.updateHUD(currentHole, currentState == PUTTING ? "Putter" : player.getClubName(), parForHole, player.getShotsOnCurrentHole(), scoreRelativeToPar);

	if (currentState == MENU)
	{
		mainMenu.updateMenu(m_window, currentState);
	}

	if (currentState == PLAYING)
	{
		player.updatePlayer(t_deltaTime);
		camera.updateCamera(player.getBallPositon(), player.isTheBallMoving());
		checkIfPutting();
		checkIfInHole();
		checkIfInWater();
		checkIfInBunker();
		checkTreeCollisions();
		sandParticles.updateSandParticles(t_deltaTime);
		waterParticles.updateWaterParticles(t_deltaTime);
		ballTrail.updateTrailParticles(t_deltaTime, player.getBallPositon(), player.isTheBallMoving());

		if (waitingForWaterReset && waterSplashDelay.getElapsedTime().asSeconds() >= 1.0f)
		{
			waitingForWaterReset = false;
			player.addPenaltyShot();
		}

	}
	else if (currentState == PUTTING)
	{
		puttingSystem.updatePutting(t_deltaTime);

		if (puttingSystem.isBallInHole() && !waitingForTransition)
		{
			std::cout << "Ball in cup\n";
			waitingForTransition = true;
			holeTransitionDelay.restart();
		}
		if (waitingForTransition && holeTransitionDelay.getElapsedTime().asSeconds() >= 1.5f)
		{
			waitingForTransition = false;
			nextLevel();
		}

		if (puttingSystem.isPuttComplete() && !puttingSystem.isBallInHole())
		{
			sf::Vector2f ballPos = player.getBallPositon();
			if (!gameLevel.isBallOnGreen(ballPos))
			{
				currentState = PLAYING;
				puttingSystem.exitPuttingMode();
			}
		}
	}
	if (currentState == BUILDING)
	{
		levelBuilder.updateLevelBiulder(m_window);
	}

	if (currentState == GAME_OVER)
	{
		gameOverScreen.update(m_window);
	}
}

/// <summary>
/// draw the frame and then switch buffers
/// </summary>
void Game::render()
{
	m_window.clear(ULTRAMARINE);

	if (currentState == PLAYING)
	{
		camera.applyGameView(m_window);
		gameLevel.renderLevel(m_window);
		//gameLevel.renderDebug(m_window);
		ballTrail.renderTrail(m_window);
		player.renderPlayer(m_window);
		sandParticles.renderParticles(m_window);
		waterParticles.renderWaterParticles(m_window);
		camera.applyHUDView(m_window);
		if (player.getCurrentShotState() != SHOT_EXECUTE)
		{
			player.renderPlayerUI(m_window);
		}
		hud.renderHUD(m_window);
	}
	else if (currentState == PUTTING)
	{
		puttingSystem.render(m_window);
		hud.renderHUD(m_window);
	}
	else if (currentState == MENU)
	{
		mainMenu.renderMenu(m_window);
	}
	else if (currentState == BUILDING)
	{
		m_window.setView(m_window.getDefaultView());
		levelBuilder.renderLevelBuilder(m_window);
	}
	else if (currentState == GAME_OVER)
	{
		gameOverScreen.render(m_window);
	}
	m_window.display();
}

/// <summary>
/// load the font and setup the text message for screen
/// </summary>
void Game::setupTexts()
{
	if (!m_jerseyFont.openFromFile("ASSETS\\FONTS\\Jersey20-Regular.ttf"))
	{
		std::cout << "problem loading arial black font" << std::endl;
	}
	m_DELETEwelcomeMessage.setFont(m_jerseyFont);
	m_DELETEwelcomeMessage.setString("SFML Game");
	m_DELETEwelcomeMessage.setPosition(sf::Vector2f{ 205.0f, 240.0f });
	m_DELETEwelcomeMessage.setCharacterSize(96U);
	m_DELETEwelcomeMessage.setOutlineColor(sf::Color::Black);
	m_DELETEwelcomeMessage.setFillColor(sf::Color::Red);
	m_DELETEwelcomeMessage.setOutlineThickness(2.0f);

}

/// <summary>
/// load the texture and setup the sprite for the logo
/// </summary>
void Game::setupSprites()
{
	if (!m_DELETElogoTexture.loadFromFile("ASSETS\\IMAGES\\SFML-LOGO.png"))
	{
		// simple error message if previous call fails
		std::cout << "problem loading logo" << std::endl;
	}
	
	m_DELETElogoSprite.setTexture(m_DELETElogoTexture,true);// to reset the dimensions of texture
	m_DELETElogoSprite.setPosition(sf::Vector2f{ 150.0f, 50.0f });
}

/// <summary>
/// load sound file and assign buffers
/// </summary>
void Game::setupAudio()
{
	if (!m_DELETEsoundBuffer.loadFromFile("ASSETS\\AUDIO\\beep.wav"))
	{
		std::cout << "Error loading beep sound" << std::endl;
	}
	//m_DELETEsound.play(); // test sound
}

void Game::setupCamera()
{
	camera.setupCamera(m_window, player.getBallPositon());
}

void Game::checkIfPutting()
{
	sf::Vector2f ballPosition = player.getBallPositon();

	if (gameLevel.isBallOnGreen(ballPosition) && !player.isTheBallMoving())
	{
		currentState = PUTTING;
		puttingSystem.enterPutting(player.getBall(), gameLevel.getHolePosition(), player.getShotCounterReference());
	}
}

void Game::checkIfInWater()
{
	if (waitingForWaterReset) return;

	if (!player.isTheBallMoving()) return;

	if (player.getBall()->isBallInFlight())
	{
		return;
	}

	sf::Vector2f ballPosition = player.getBallPositon();

	if (gameLevel.isBallInWater(ballPosition))
	{
		waterParticles.emitWaterParticles(ballPosition);
		playSplashSound();
		player.getBall()->stopBallAtPosition(ballPosition);
		player.getBall()->setVisible(false);
		waitingForWaterReset = true;
		waterSplashDelay.restart();
	}
}

void Game::checkIfInBunker()
{
	sf::Vector2f ballPosition = player.getBallPositon();
	bool isNowInBunker = gameLevel.isBallInBunker(ballPosition);

	if (isNowInBunker && !wasInBunkerOnLastFrame)
	{
		if (player.getBall()->isBallInFlight())
		{
			return;
		}
		//std::cout << "Ball in bunker!\n";
		player.stopTheBallAtPosition(ballPosition);
		player.setInBunker(true);
		sandParticles.emitParticles(ballPosition);
	}
	else if (!isNowInBunker && !player.isTheBallMoving())
	{
		player.setInBunker(false);
	}

	wasInBunkerOnLastFrame = isNowInBunker;
}

void Game::checkTreeCollisions()
{
	if (!player.isTheBallMoving()) return;

	if (player.getBall()->getBallHeight() > TREE_CLEARANCE_HEIGHT)
	{
		return;
	}

	sf::Vector2f ballPosition = player.getBallPositon();
	sf::Vector2f ballRestPosition;

	if (gameLevel.checkTreeCollision(ballPosition, ballRestPosition))
	{
		player.stopTheBallAtPosition(ballRestPosition);
	}
}

void Game::checkIfInHole()
{
	if (player.isTheBallMoving()) return;

	sf::Vector2f ballPosition = player.getBallPositon();

	if (gameLevel.isBallInHole(ballPosition))
	{
		std::cout << "Ball in hole!\n";
	}
}

void Game::playSplashSound()
{
	splashSound.play();
}

void Game::loadLevel(const std::string& t_levelFilePath)
{
	gameLevel.loadLevelDataFromFile(t_levelFilePath);
	player.placeBallAtPosition(gameLevel.getTeeBoxPosition());
	player.getBall()->setResetPosition(gameLevel.getTeeBoxPosition());
	player.setHolePosition(gameLevel.getHolePosition());
	player.initialPositionAimpoint(gameLevel.getHolePosition());
	player.resetShotsOnCurrentHole();
	camera.setupCamera(m_window, player.getBallPositon());
	parForHole = gameLevel.getParScoreForLevel();
}

void Game::nextLevel()
{
	scoreRelativeToPar += player.getShotsOnCurrentHole() - parForHole;
	
	currentHole++;
	if (currentHole - 1 < levelFilePaths.size())
	{
		loadLevel(levelFilePaths[currentHole - 1]);
	}
	else
	{
		currentState = GAME_OVER;
		gameOverScreen.show(scoreRelativeToPar);
	}
}




