#include "Billboard.hpp"

Billboard::Billboard(Vector2 position, bool isLeftSide, float ofsetMultiplier)
	: billboardSprite(Globals::TEXTUREBILLBOARDPATH, BILLBOARDWIDTH, BILLBOARDHEIGHT)
{
	Position	= position;
	IsLeftSide	= isLeftSide;
	OffsetMultiplier	= ofsetMultiplier;
	BillboardRectangle	= { Position.x, Position.y, (float)BILLBOARDWIDTH, (float)BILLBOARDHEIGHT };
}

Billboard::~Billboard()
{
}

void Billboard::Update(float speed, Road& road)
{
	Position.y += speed;
	Position.x = road.GetRoadsideX(Position.y, IsLeftSide, OffsetMultiplier);
	UpdateScaleFactor();
	UpdateRectangle();
	
}

void Billboard::UpdateRectangle()
{
	float scaledW = BILLBOARDWIDTH * ScaleFactor;
	float scaledH = BILLBOARDHEIGHT * ScaleFactor;

	BillboardRectangle.x = Position.x - scaledW * 0.5f;
	BillboardRectangle.y = Position.y - scaledH * 0.5f;
	BillboardRectangle.width	= scaledW;
	BillboardRectangle.height	= scaledH;
}

void Billboard::UpdateScaleFactor()
{
	float normalized = (Position.y - Globals::HORIZON) / (Globals::SCREENHEIGHT - Globals::HORIZON);
	normalized	= Clamp(normalized, 0.0f, 1.0f);
	ScaleFactor = 1.50f * (0.2f + normalized);
}

void Billboard::Draw()
{
	billboardSprite.DrawSprite(0, Position, false, ScaleFactor, WHITE);
}

Vector2 Billboard::GetPosition() const
{
	return Position;
}

Rectangle Billboard::GetRectangle() const
{
	return BillboardRectangle;
}