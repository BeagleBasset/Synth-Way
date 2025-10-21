/**
 * JMJ
 *
 * GameStateEnum.hpp
 * -----------------
 *
 * Enumerations defining the primary game states and
 * sub-states for the play phase.
 */

#pragma once

enum class GameStateEnum
{
	MENU,
	PLAY,
	HIGHSCORE
};

enum class PlaySubState
{
    FADING_IN,
    COUNTDOWN,
    PLAYING,
    GAME_OVER
};