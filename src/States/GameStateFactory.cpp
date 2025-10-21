#include "GameStateFactory.hpp"

std::unique_ptr<IGameState> GameStateFactory::CreateState(GameStateEnum state)
{
	switch (state)
	{
	case GameStateEnum::MENU:
		return std::make_unique<MenuState>();
	case GameStateEnum::PLAY:
		return std::make_unique<PlayState>();
	case GameStateEnum::HIGHSCORE:
		return std::make_unique<HighScoreState>();
	default:
		return nullptr;
	}
}
