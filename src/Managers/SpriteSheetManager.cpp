#include "SpriteSheetManager.hpp"

SpriteSheetManager::SpriteSheetManager(const char* path, int spriteWidth, int spriteHeight)
{
	spriteSheet			= LoadTexture(path);
	this->spriteWidth	= spriteWidth;
	this->spriteHeight	= spriteHeight;
	spritesPerRow		= spriteSheet.width / spriteWidth;
	totalSprites		= (spriteSheet.width / spriteWidth) * (spriteSheet.height / spriteHeight);
}

SpriteSheetManager::~SpriteSheetManager()
{
	UnloadTexture(spriteSheet);
}

void SpriteSheetManager::DrawSprite(int index, Vector2 position, bool mirror, float scale, Color tint)
{
	if (index < 0 || index >= totalSprites)
		return;

	int row = index / spritesPerRow;
	int col = index % spritesPerRow;


	Rectangle sourceRect = { col * spriteWidth, row * spriteHeight, (float)spriteWidth, (float)spriteHeight };
	Rectangle destRect = { position.x, position.y, (float)spriteWidth * scale, (float)spriteHeight * scale };

	if (mirror)
	{
		sourceRect.x = col * spriteWidth; 
		sourceRect.width = -spriteWidth;
	}

	Vector2 origin = { destRect.width / 2, destRect.height / 2 };

	DrawTexturePro(spriteSheet, sourceRect, destRect, origin, 0.0f, tint);
}

int SpriteSheetManager::GetSpriteCount() const
{
	return totalSprites;
}
