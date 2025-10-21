/**
 * JMJ
 *
 * MenuState.hpp
 * --------------
 *
 * Implements the main menu state of the racing game.
 *
 * Responsibilities:
 * - Handles the display and navigation of the main menu.
 * - Manages button selection, visual feedback, and input handling.
 * - Plays fade-in/fade-out transitions when entering or leaving the menu.
 * - Draws background and animated buttons using sprite sheets.
 *
 * Dependencies:
 * - raylib: for rendering textures and input detection.
 * - IGameState: base interface defining game state structure.
 * - Game: for state management and transitioning to other game states.
 * - SpriteSheetManager: handles button sprite animation and drawing.
 * - FadeManager: manages fade transitions between states.
 * - Globals.hpp: provides constants for screen dimensions and colors.
 *
 * Notes:
 * - Uses a blinking effect to indicate the currently selected button.
 * - SelectedIndex determines which button is currently highlighted.
 * - ButtonPressed triggers state transitions or menu actions.
 * - FadeManager ensures smooth visual transitions between states.
 * - The menu background is rendered from a loaded Texture2D.
 */

#pragma once
#include <raylib.h>

#include "IGameState.hpp"
#include "Globals.hpp"
#include "Game.hpp"
#include "Managers/SpriteSheetManager.hpp"
#include "Managers/FadeManager.hpp"

class MenuState : public IGameState
{
public:
	MenuState();
	~MenuState();

	// --IGameState--
	void OnEnter() override;
	void OnExit() override;
	void Update() override;
	void Draw() override;
private:
	// --Button Methods--
	void UpdateButtonState();
	void DrawButtons();
private:
	FadeManager fadeManager;
	Texture2D Background;
	SpriteSheetManager ButtonSprite;

	// --Button Variables--
	bool ButtonPressed{ false };
	int SelectedIndex{ 0 };
	float BlinkTimer{ 0.0f };
};

