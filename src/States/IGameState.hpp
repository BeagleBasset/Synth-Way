/**
 * JMJ
 *
 * IGameState.hpp
 * ---------------
 *
 * Defines the interface for all game states in the state machine architecture.
 *
 * Responsibilities:
 * - Provides a unified structure for implementing game states (e.g. MenuState, PlayState, HighScoreState).
 * - Defines lifecycle methods (OnEnter, OnExit) for state transitions.
 * - Enforces implementation of core game loop functions (Update, Draw) for each state.
 *
 * Dependencies:
 * - None (pure interface).
 *
 * Notes:
 * - OnEnter() and OnExit() can be optionally overridden to handle setup/cleanup logic.
 * - Update() should handle game logic specific to the state.
 * - Draw() should handle rendering for that state.
 * - Protected constructor ensures instantiation only through derived classes.
 */

#pragma once

class IGameState
{
public:
	virtual ~IGameState() = default;
	virtual void OnEnter() { };
	virtual void OnExit() { };
	virtual void Update() = 0;
	virtual void Draw() = 0;
protected:
	IGameState() = default;
};