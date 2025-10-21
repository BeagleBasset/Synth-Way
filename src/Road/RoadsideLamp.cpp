#include "RoadsideLamp.hpp"

RoadsideLamp::RoadsideLamp(Vector2 position, bool isLeftSide, bool isBlinking)
	: lampSprite(Globals::TEXTURELAMPPATH, LAMPWIDTH, LAMPHEIGHT)
{
	Position			= position;
	IsBlinking			= isBlinking;
	IsLeftSide			= isLeftSide;
	OffsetMultiplier	= IsLeftSide ? OFFSETMULTIPLIERLEFT : OFFSETMULTIPLIERRIGHT;
	LampRectangle		= { Position.x, Position.y, (float)LAMPWIDTH, (float)LAMPHEIGHT };
}

RoadsideLamp::~RoadsideLamp()
{

}

void RoadsideLamp::Update(float speed, Road& road)
{
	Position.y += speed;
	Position.x = road.GetRoadsideX(Position.y, IsLeftSide, OffsetMultiplier);
	UpdateLampState(GetFrameTime());
	UpdateScaleFactor();
	UpdateRectangle();
}

void RoadsideLamp::UpdateRectangle()
{
	float scaledW = LAMPWIDTH * ScaleFactor;
	float scaledH = LAMPHEIGHT * ScaleFactor;

	if(IsLeftSide)
		LampRectangle.x = Position.x - scaledW * 0.5f;
	else
		LampRectangle.x = Position.x;

	LampRectangle.y			= Position.y - scaledH * 0.5f;
	LampRectangle.width		= scaledW / 2;
	LampRectangle.height	= scaledH;
}

void RoadsideLamp::UpdateScaleFactor()
{
	float normalized = (Position.y - Globals::HORIZON) / (Globals::SCREENHEIGHT - Globals::HORIZON);
	normalized	= Clamp(normalized, 0.0f, 1.0f);
	ScaleFactor = 1.50f * (0.2f + normalized);
}

void RoadsideLamp::UpdateLampState(float dt)
{
	static float lampTimer = 0.0f;
	static bool isOn = false;

	lampTimer += dt;

	const float BLINK_INTERVAL = 0.5f; 

	if (lampTimer >= BLINK_INTERVAL)
	{
		lampTimer = 0.0f;
		isOn = !isOn;     
	}

	if (IsBlinking)
		LampSpriteIndex = isOn ? 1 : 0;
	else
		LampSpriteIndex = 0; 
}

void RoadsideLamp::Draw()
{
	lampSprite.DrawSprite(LampSpriteIndex, Position, !IsLeftSide, ScaleFactor, WHITE);
}

Vector2 RoadsideLamp::GetPosition() const
{
	return Position;
}

Rectangle RoadsideLamp::GetRectangle() const
{
	return LampRectangle;
}
