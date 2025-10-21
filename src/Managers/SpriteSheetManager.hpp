/**
 * JMJ
 *
 * SpriteSheetManager.hpp
 * ----------------------
 *
 * Handles loading, managing, and drawing of sprite sheets.
 *
 * Responsibilities:
 * - Loads a sprite sheet texture from file.
 * - Calculates number of sprites per row and total sprites.
 * - Draws individual sprites at a specified position, scale, and tint.
 * - Supports horizontal mirroring for directional animations.
 *
 * Dependencies:
 * - raylib: for Texture2D, Vector2, Color, and drawing functions.
 *
 * Notes:
 * - The sprite sheet is assumed to be a grid of equally sized sprites.
 * - `DrawSprite` can apply scaling and color tint.
 * - Mirroring flips the sprite horizontally to allow directional animations.
 * - `GetSpriteCount` returns the total number of sprites in the sheet.
 * - Intended to be used for buttons, lamps, numbers, or any animated UI/game object.
 */

#pragma once
#include <raylib.h>

class SpriteSheetManager
{
public:
	SpriteSheetManager(const char* path, int spriteWidth, int spriteHeight);
	~SpriteSheetManager();

	void DrawSprite(int index, Vector2 position, bool mirror, float scale, Color tint = WHITE );
	int GetSpriteCount() const;
private:
	// --Variables-- 
	int spriteWidth;
	int spriteHeight;
	int spritesPerRow;
	int totalSprites;
	Texture2D spriteSheet;
};

