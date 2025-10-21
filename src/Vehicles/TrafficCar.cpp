#include "TrafficCar.hpp"

TrafficCar::TrafficCar(const char* texturePath, Vector2 startPos, float speed, bool isoncoming, float scaleFactor, int laneIndex)
	: carSprite(texturePath, Globals::CARWIDTH, Globals::CARHEIGHT)
{
	Position    = startPos;
	Speed       = speed;
	IsOnComing  = isoncoming;
	LaneIndex   = laneIndex;
	ScaleFactor = scaleFactor;

	if (IsOnComing)
		carState = TrafficCarStates::FRONT;
	else
		carState = TrafficCarStates::BACK;
}

TrafficCar::~TrafficCar()
{
}

void TrafficCar::Draw()
{
	carSprite.DrawSprite((int)carState, Position, Mirror, ScaleFactor, WHITE);
}

void TrafficCar::Update(float playerSpeed, Road& road)
{
	if(IsOnComing)
		Position.y += Speed + playerSpeed * 0.5f;
	else
		Position.y -= Speed - playerSpeed * 0.5f;

	UpdateCarState(road.GetCurvature());
	UpdateScaleFactor();
	Position.x = road.GetLaneCenter(Position.y, LaneIndex);
	UpdateCarRectangle();
}

void TrafficCar::UpdateCarState(float curvature)
{
    bool isFront = IsOnComing;

    Mirror = false;
    carState = isFront ? TrafficCarStates::FRONT : TrafficCarStates::BACK;

    if (curvature < Globals::LIGHTTURNLEFT) {
        carState = isFront ? TrafficCarStates::FRONTLIGHTTURN : TrafficCarStates::BACKLIGHTTURN;
        Mirror = !isFront; 
    }

    if (curvature < Globals::TURNLEFT) {
        carState = isFront ? TrafficCarStates::FRONTTURN : TrafficCarStates::BACKTURN;
        Mirror = !isFront;
    }

    if (curvature > Globals::LIGHTTURNRIGHT) {
        carState = isFront ? TrafficCarStates::FRONTLIGHTTURN : TrafficCarStates::BACKLIGHTTURN;
        Mirror = isFront;
    }

    if (curvature > Globals::TURNRIGHT) {
        carState = isFront ? TrafficCarStates::FRONTTURN : TrafficCarStates::BACKTURN;
        Mirror = isFront;
    }
}

void TrafficCar::UpdateCarRectangle()
{
    float scaledOffsetX = CarOffsetX * ScaleFactor;
    float scaledOffsetY = CarOffsetY * ScaleFactor;

    CarRectangle.x = Position.x - scaledOffsetX;
    CarRectangle.y = Position.y - (scaledOffsetY / 2);

    CarRectangle.width  = 2 * CarOffsetX * ScaleFactor;
    CarRectangle.height = CarOffsetY * ScaleFactor;
}

void TrafficCar::UpdateScaleFactor()
{
    float normalized = (Position.y - Globals::HORIZON) / (Globals::SCREENHEIGHT - Globals::HORIZON);
    normalized = Clamp(normalized, 0.0f, 1.0f);
	ScaleFactor = 0.2f + normalized; 
}

Vector2 TrafficCar::GetPosition()
{
	return Position;
}

Rectangle TrafficCar::GetRectangle()
{
	return CarRectangle;
}