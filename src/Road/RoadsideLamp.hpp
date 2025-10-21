/**
 * JMJ
 *
 * RoadsideLamp.hpp
 * ----------------
 *
 * Represents a single roadside lamp in the racing game.
 *
 * Responsibilities:
 * - Maintains lamp position, scale, and orientation (left/right side of the road).
 * - Handles blinking animation for dynamic lighting effects.
 * - Updates lamp position and scale based on car speed and road perspective.
 * - Draws the lamp sprite on screen with appropriate scaling and mirroring.
 *
 * Dependencies:
 * - raylib: for Vector2, Rectangle, and drawing functions.
 * - raymath: for scaling calculation.
 * - Globals.hpp: for global constants like screen metrics and scaling factors.
 * - Road: for calculating lamp position relative to road curvature and perspective.
 * - SpriteSheetManager: for managing animated lamp sprites.
 *
 * Notes:
 * - OffsetMultiplier determines lamp's lateral position relative to the road.
 * - ScaleFactor adjusts the lamp size based on distance and perspective.
 * - Mirror flips the sprite when needed to maintain correct visual orientation.
 * - LampSpriteIndex tracks the current animation frame for blinking effects.
 * - Lamp rectangle is updated each frame to match the sprite and scale.
 * - Constants like LAMPWIDTH, LAMPHEIGHT, and OFFSETMULTIPLIER control appearance and placement.
 */

#pragma once
#include<raylib.h>
#include<raymath.h>

#include"Globals.hpp"
#include"Road.hpp"
#include"Managers/SpriteSheetManager.hpp"
class RoadsideLamp
{
public:
	RoadsideLamp(Vector2 position, bool isLeftSide, bool isBlinking);
	~RoadsideLamp();

	void Draw();
	void Update(float speed, Road& road);

	// --Getters--
	Vector2 GetPosition() const;
	Rectangle GetRectangle() const;
private:
	// --Internal Update Methods--
	void UpdateRectangle();
	void UpdateScaleFactor();
	void UpdateLampState(float dt);
private:
	// --Variables--
	float OffsetMultiplier;
	float ScaleFactor;
	bool IsLeftSide;
	bool IsBlinking;
	bool Mirror{ false };
	int LampSpriteIndex{ 0 };

	// --Constants--
	const float OFFSETMULTIPLIERRIGHT{ 1.75f };
	const float OFFSETMULTIPLIERLEFT{ 0.75f };
	const int LAMPWIDTH{ 64 };
	const int LAMPHEIGHT{ 256 };

	Vector2 Position;
	SpriteSheetManager lampSprite;
	Rectangle LampRectangle;
};

