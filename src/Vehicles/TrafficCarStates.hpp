/**
 * JMJ
 *
 * TrafficCarStates.hpp
 * -------------------
 *
 * Defines the possible states for AI-controlled traffic cars.
 *
 * Responsibilities:
 * - Provides discrete states to control traffic car behavior and animations.
 * - Used by TrafficCar to determine sprite frame, turning behavior, and movement logic.
 *
 * Dependencies:
 * - None (pure enum definition).
 *
 * Notes:
 * - FRONT: Car is coming toward the player (oncoming traffic).
 * - BACK: Car is moving in the same direction as the player.
 * - FRONTLIGHTTURN: Oncoming car making a slight turn.
 * - FRONTTURN: Oncoming car making a sharp turn.
 * - BACKLIGHTTURN: Car in the same direction making a slight turn.
 * - BACKTURN: Car in the same direction making a sharp turn.
 * - These states help TrafficCar choose correct sprite frames and simulate realistic traffic movement.
 */

#pragma once

enum TrafficCarStates
{
	FRONT = 0,
	BACK = 1,
	FRONTLIGHTTURN = 2,
	FRONTTURN = 3,
	BACKLIGHTTURN = 4,
	BACKTURN = 5
};