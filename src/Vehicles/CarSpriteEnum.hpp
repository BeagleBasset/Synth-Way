/**
* JMJ
* 
* CarSpriteEnum.hpp
* -----------------
* 
* Enumerates the possible animation states for the player's car sprite.
* Used by the Car and TrafficCar classes to select the correct frame from
* the sprite sheet based on driving behavior (e.g., turning or braking).
* 
* Values:
* - FORWARD     — Car is driving straight ahead.
* - BREAK       — Car is braking or slowing down sharply.
* - LIGHTTURN   — Car is taking a light curve.
* - TURN        — Car is taking a sharp turn.
*/

#pragma once

enum class CarSateEnum
{
	FOWARD = 0,
	BREAK = 1,
	LIGHTTURN = 2,
	TURN = 3,
};