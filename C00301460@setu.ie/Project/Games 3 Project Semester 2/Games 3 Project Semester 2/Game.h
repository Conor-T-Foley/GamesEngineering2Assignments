/// <summary>
/// author Pete Lowe May 2025
/// you need to change the above line or lose marks
/// Also don't have any member properties called Delete...
/// </summary>
#ifndef GAME_HPP
#define GAME_HPP
#pragma warning( push )
#pragma warning( disable : 4275 )
// ignore this warning
// C:\SFML - 3.0.0\include\SFML\System\Exception.hpp(41, 47) : 
// warning C4275 : non dll - interface class 'std::runtime_error' used as base for dll - interface class 'sf::Exception'

/// <summary>
/// include guards used so we don't process this file twice
/// same as #pragma once
/// Don't forget the #endif at the bottom
/// </summary>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Level.h"
#include "Player.h"
#include "MainMenu.h"
#include "GameState.h"
#include "Putting.h"
#include "HUD.h"
#include "SandParticles.h"
#include "WaterParticles.h"
#include "TrailParticles.h"
#include "Camera.h"
#include "LevelBuilder.h"
#include "GameOverScreen.h"

const sf::Color ULTRAMARINE{ 5, 55,242,255 }; // const colour



class Game
{
public:
	Game();
	~Game();
	void run();

private:

	void processEvents();
	void processKeys(const std::optional<sf::Event> t_event);
	void checkKeyboardState();
	void update(sf::Time t_deltaTime);
	void render();
	
	void setupTexts();
	void setupSprites();
	void setupAudio();
	void setupCamera();

	void checkIfPutting();
	void checkIfInWater();
	void checkIfInBunker();
	void checkTreeCollisions();
	void checkIfInHole();

	void playSplashSound();
	
	void loadLevel(const std::string& t_levelFilePath);
	void nextLevel();

	std::vector<std::string> levelFilePaths = {
		"ASSETS\\LEVELS\\level1.yaml",
		"ASSETS\\LEVELS\\level2.yaml",
		"ASSETS\\LEVELS\\level3.yaml"
	};

	sf::RenderWindow m_window; // main SFML window
	sf::Font m_jerseyFont;// font used by message
	
	sf::Text m_DELETEwelcomeMessage{ m_jerseyFont }; // text used for message on screen
	sf::Texture m_DELETElogoTexture;//  texture used for sfml logo
	sf::Sprite m_DELETElogoSprite{ m_DELETElogoTexture }; // sprite used for sfml logo
	
	sf::SoundBuffer m_DELETEsoundBuffer; // buffer for beep sound
	sf::Sound m_DELETEsound{ m_DELETEsoundBuffer }; // sound object to play
	bool m_DELETEexitGame; // control exiting game

	Level gameLevel;
	Player player;
	GameState currentState;
	MainMenu mainMenu;
	Putting puttingSystem;
	LevelBuilder levelBuilder;
	
	HUD hud;
	int currentHole = 1;
	int scoreRelativeToPar = 0;
	int parForHole = 4;

	sf::SoundBuffer splashBuffer;
	sf::Sound splashSound;

	SandParticles sandParticles;
	bool wasInBunkerOnLastFrame = false;

	WaterParticles waterParticles;

	TrailParticles ballTrail;

	Camera camera;

	const float TREE_CLEARANCE_HEIGHT = 40.0f;

	sf::Clock holeTransitionDelay;
	bool waitingForTransition = false;

	sf::Clock waterSplashDelay;
	bool waitingForWaterReset = false;

	GameOverScreen gameOverScreen;
	bool gameOverScreenShown = false;
};

#pragma warning( pop ) 
#endif // !GAME_HPP

