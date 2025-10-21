/**
 * JMJ
 * 
 * Billboard.hpp
 * --------------
 * 
 * Represents a roadside billboard in the racing game.
 * Each billboard has a position, scale factor, and can appear
 * on the left or right side of the road.
 * 
 * Responsibilities:
 * - Update its position relative to the player speed and road curvature.
 * - Draw itself on the screen using its SpriteSheetManager.
 * - Provide collision rectangle for game logic.
 * 
 * Dependencies:
 * - raylib (Vector2, Rectangle)
 * - raymath (ScaleFactor calculation)
 * - Globals.hpp for game constants
 * - Road.hpp for lane/curvature calculations
 * - SpriteSheetManager.hpp for sprite rendering
*/


#pragma once
#include<raylib.h>
#include<raymath.h>

#include"Globals.hpp"
#include"Road.hpp"
#include"Managers/SpriteSheetManager.hpp"

class Billboard
{
public:
	Billboard(Vector2 position, bool isLeftSide, float offsetMultiplier);
	~Billboard();

	void Draw();
	void Update(float speed, Road& road);

	// --Getters--
	Vector2		GetPosition() const;
	Rectangle	GetRectangle() const;
private:
	void UpdateRectangle();
	void UpdateScaleFactor();
private:
	float ScaleFactor;
	float OffsetMultiplier;
	float BillboardOffsetX{ 1 };
	float BillboardOffsetY{ 1 };
	bool IsLeftSide;

	// --CONSTANTS--
	static constexpr int BILLBOARDWIDTH{ 256 };
	static constexpr int BILLBOARDHEIGHT{ 256 };


	Vector2 Position;
	Rectangle BillboardRectangle;
	SpriteSheetManager billboardSprite;
};

