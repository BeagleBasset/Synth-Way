/**
 * JMJ
 *
 * HighScoreState.hpp
 * -----------------
 * Represents the high score screen of the game.
 * Handles displaying highscores, user input for new highscore entries,
 * and navigation back to other game states.
 *
 * Depends on:
 * - IGameState (base interface for all game states)
 * - FadeManager (for fade in/out effects)
 * - SpriteSheetManager (for button sprites)
 *
 */

#pragma once
#include <raylib.h>
#include <vector>

#include "Managers/FadeManager.hpp"
#include "Managers/SpriteSheetManager.hpp"
#include "IGameState.hpp"
#include "Game.hpp"

struct HighScoreEntry
{
	char name[16];
	int score;
};


class HighScoreState : public IGameState
{
public:
	HighScoreState();
	~HighScoreState();

	// --IGameState-- //
	void OnEnter() override;
	void OnExit() override;
	void Update() override;
	void Draw() override;
private:
	// --Button Handlings--
	void UpdateButtonState();
	void DrawButtons();

	// --HighScore Handling--
	void LoadHighScores();
	void DrawHighScores(std::vector<HighScoreEntry> drawScores, bool isNewHighscore);
	bool IsNewHighScore(int score);
	void UpdateNewHighScore();
	bool UpdateCursorBlink();
	void ConfirmNewHighScoreEntry();
	void SaveHighScoresToFile();
	void SetNewHighScoreVector();
	void SetVariablesAfterEntry();
	std::vector<HighScoreEntry> MakeTempList();

	// --Drawing Helpers--
	Color GetColorForIndex(int index);
	void DrawInputField(int height);
	void DrawCongratsText();
	void DrawRank(int index, int height, Color lineColor);
	void DrawUserInput(int height, Color lineColor, bool showCursor);
	void DrawScore(int height, Color lineColor, int score);
	
	// --Input Handlings--
	void HandleUserInput();
	void HandleBackspace();
private:
	// -- Score Variables --
	int Score;
	bool IsNewHighScoreFlag{ false };
	int NewHighScoreIndex{ -1 };
	std::string InputName;
	bool NameEntered{ false };

	// -- UI Constants --
	float const BUTTONHEIGHTOFFSET{ 58.0f };
	float const QUITBUTTONSWIDTHOFFSET{ 150.0f };
	float const PLAYBUTTONWIDTHOFFSET{ 150.0f };
	const int FontSize{ 40 };
	const int StartY{ 255 };
	const int LineHeight{ 70 };
	const int RankX{ 81 };
	const int NameX{ 141 };
	const int ScoreRightX{ 923 };

	// -- Button Variables --
	bool ButtonPressed{ false };
	int SelectedIndex{ 0 };
	float BlinkTimer{ 0.0f };
	
	Texture2D Background;
	
	// -- Managers --
	FadeManager fadeManager;
	SpriteSheetManager ButtonSprite;
	std::vector<HighScoreEntry> HighScores;
	std::vector<HighScoreEntry> TempList;
	std::vector<HighScoreEntry> DrawList;
	Color silver;
	Color bronze;
};

