/**
 * JMJ
 *
 * GameStateFactory.hpp
 * --------------------
 *
 * Factory class responsible for creating concrete game state objects.
 *
 * This class encapsulates the logic of instantiating different game states
 * (Menu, Play, High Score) based on the provided GameStateEnum value.
 */

#pragma once
#include <memory>
#include <string>

#include "IGameState.hpp"
#include "GameStateEnum.hpp"
#include "MenuState.hpp"
#include "PlayState.hpp"
#include "HighScoreState.hpp"

class GameStateFactory
{
public:
	static std::unique_ptr<IGameState> CreateState(GameStateEnum state);
};

