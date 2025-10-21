/**
 * JMJ
 *
 * TrafficCar.hpp
 * --------------
 *
 * Represents an AI-controlled car in the racing game.
 *
 * Responsibilities:
 * - Simulates traffic cars that move along the road, either in the same or opposite direction.
 * - Updates position, scale, and state based on player speed and road curvature.
 * - Draws the car with appropriate sprite, scale, and orientation.
 * - Inherits from Car for base movement and collision properties.
 *
 * Dependencies:
 * - raylib: for Vector2, Rectangle, and drawing functions.
 * - raymath: for scale calculation.
 * - Car: base class providing movement and collision logic.
 * - Globals.hpp: for game-wide constants and scaling.
 * - SpriteSheetManager: for animated car sprites.
 * - TrafficCarStates.hpp: defines AI car behavior states.
 * - Road: used to calculate car positioning along the road and lane.
 *
 * Notes:
 * - ScaleFactor adjusts the car size based on perspective/distance.
 * - CarOffsetX/Y centers the car sprite relative to its position.
 * - IsOnComing determines if the car moves toward the player or in the same direction.
 * - LaneIndex defines the lane in which the car travels.
 * - Overrides Car virtual functions for state updates and rectangle recalculation.
 */

#pragma once
#include <raylib.h>
#include <raymath.h>

#include "Car.hpp"
#include "Globals.hpp"
#include "Managers/SpriteSheetManager.hpp"
#include "TrafficCarStates.hpp"
#include "Road/Road.hpp"

class TrafficCar : public Car
{
public:
	TrafficCar(const char* texturePath, Vector2 startPos, float speed, bool isoncoming, float scaleFactor, int laneIndex);
	~TrafficCar();

	void Draw();
	void Update(float playerSpeed, Road& road);

	// --Getters--
	float GetSpeed();
	Vector2 GetPosition();
	Rectangle GetRectangle();
private:
	// --Virtual Update Helpers (from Car.hpp)--
	void UpdateCarState(float curvature) override;
	void UpdateCarRectangle() override;
	void UpdateScaleFactor();
private:
	float	ScaleFactor{ 0.250f };
	float	CarOffsetY{ 64 };
	float	CarOffsetX{ 64 };
	bool	IsOnComing;
	int		LaneIndex;

	SpriteSheetManager carSprite;
	TrafficCarStates carState;
};

