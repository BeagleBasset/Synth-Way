/**
 * JMJ
 *
 * PlayState.hpp
 * --------------
 *
 * Core gameplay state — the heart of the racing game.
 *
 * Responsibilities:
 * - Manages the main gameplay loop: updating the car, road, traffic, and roadside assets.
 * - Handles transitions between sub-states (countdown, playing, game over, fade-in).
 * - Tracks score, distance, and player progress during the race.
 * - Manages all rendering related to gameplay: background, UI, score, countdown, and game-over visuals.
 * - Controls background music and fade effects for a polished gameplay experience.
 *
 * Dependencies:
 * - raylib: for rendering, textures, colors, and audio (Music).
 * - IGameState: provides the game state interface structure.
 * - Game: allows state transitions and global game access.
 * - Globals.hpp: defines global constants (screen dimensions, file paths etc.).
 * - Road: provides track geometry and segment data.
 * - Car: represents the player’s vehicle (position, speed, collision box).
 * - TrafficManager: spawns and updates traffic vehicles and collision detection.
 * - AssetManager: spawns and manages roadside decorations (lamps, billboards).
 * - FadeManager: controls fade-in/out effects between transitions.
 * - GameStateEnum: defines sub-states like FADING_IN, COUNTDOWN, PLAYING, and GAME_OVER.
 * - SpriteSheetManager: handles animated number and UI sprites.
 *
 * Notes:
 * - Uses an internal substate system (`PlaySubState`) to organize different gameplay phases.
 * - Countdown phase displays a countdown animation before the race starts.
 * - Playing phase runs full simulation of car, traffic, and environment updates.
 * - GameOver phase freezes motion and shows blinking “GAME OVER” text in alternating colors.
 * - FadeManager ensures smooth transitions into and out of the gameplay.
 * - Score is calculated based on distance and `SCOREMULTIPLIER`.
 * - BgMusic is a shared Music reference to ensure consistent background audio handling.
 */

#pragma once
#include <raylib.h>
#include <memory>

#include "IGameState.hpp"
#include "Game.hpp"
#include "Globals.hpp"
#include "Road/Road.hpp"
#include "Vehicles/Car.hpp"
#include "Managers/TrafficManager.hpp"
#include "Managers/AssetManager.hpp"
#include "Managers/FadeManager.hpp"
#include "GameStateEnum.hpp"

class PlayState : public IGameState
{
public:
	PlayState();
	~PlayState();

	// --IGameState--
	void OnEnter() override;
	void OnExit() override;
	void Update() override;
	void Draw() override;
private:
	// --Countdown Methods--
	void UpdateCountdown();
	void DrawCountdown();

	// --Score Methods--
	void UpdateScore();
	void DrawScore();

	// --GameOver Methods
	void UpdateGameOver();
	void DrawGameOver();

	// --Helper Methods for SubStates--
	void UpdateFadeIn();
	void UpdatePlaying();
	void HandleSubStates();
private:
	int CarSpeed{ 0 };

	// --Score Variables
	int			distance{ 10 };
	int			Score{ 0 };
	float const SCOREMULTIPLIER{ 0.80f };

	// --Countdown Substate Variables
	int		CurrentIndex{ 0 };            
	bool	CountdownActive{ true };
	float	CountdownTime{ 1.0f };      
	float	NumberScale{ 2.5f };

	// --GameOver Substate Variables
	bool	BlinkVisible{ false };
	float	GameOverBlinkTimer{ 0.0f };
	
	Texture2D Background;

	// --Core Game Entities--
	Road road;
	Car car;

	// --Managers--
	SpriteSheetManager	NumberSprite;
	TrafficManager		trafficManager{ road, car };
	AssetManager		assetManager{ road, car };
	FadeManager			fadeManager;

	// --SubState Enum--
	PlaySubState CurrentSubState{ PlaySubState::FADING_IN };

	// --Colors--
	Color GAMEOVER_RED		= Color{ 255, 20, 20, 255 };
	Color GAMEOVER_BLUE		= Color{ 100, 240, 255, 255 };
	Color GAMEOVER_GREEN	= Color{ 100, 255, 150, 255 };

	// -- Music Reference --
	std::shared_ptr<Music> BgMusic;
};

