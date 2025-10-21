/**
 * JMJ
 *
 * Game.hpp
 * --------
 *
 * Core Singleton class managing the entire game lifecycle.
 * Handles initialization, main loop, and state transitions.
 *
 * Responsibilities:
 *  - Stores and manages the current IGameState instance.
 *  - Provides global access via GetInstance().
 *  - Allows state changes through ChangeState().
 *  - Shares transient data between states (e.g. scores).
 */

#pragma once
#include <raylib.h>
#include <memory>
#include <string>

#include "Globals.hpp"
#include "States/IGameState.hpp"
#include "States/GameStateFactory.hpp"

class Game
{
public:
	// -- Delete copy and assignment to enforce singleton pattern --
	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;

	static Game& GetInstance();

	void Init();
	void Run();

	void ChangeState(GameStateEnum newState);
	void RequestClose();

	void SendData(int data);
	int GetData();
private:
	Game();
	~Game();

	// -- Current state pointer --
	std::unique_ptr<IGameState> CurrentState;

	// -- Internal flags and shared data --
	bool ShouldClose{ false };
	int	SharedData{ 0 };
};

