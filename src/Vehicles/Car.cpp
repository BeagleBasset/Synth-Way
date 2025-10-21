#include "Car.hpp"

Car::Car()
	: carSprite(Globals::TEXTURECARPATH, Globals::CARWIDTH, Globals::CARHEIGHT),
	 carState(CarSateEnum::FOWARD)
{
	Position		= { (Globals::SCREENWIDTH + Globals::CARWIDTH) / 2, Globals::SCREENHEIGHT - CAROFFSETY };
	CarRectangle	= { Position.x - CAROFFSETX, Position.y - ( CAROFFSETY / 4 ), Globals::CARWIDTH / 1.2, Globals::CARHEIGHT / 2 };
	EngineSound		= LoadSound(Globals::SOUNDENGINEPATH);
	BreakSound		= LoadSound(Globals::SOUNDBREAKPATH);
	CrashSound		= LoadSound(Globals::SOUNDCRASHPATH);
}

Car::~Car()
{
	UnloadSound(EngineSound);
	UnloadSound(BreakSound);
	UnloadSound(CrashSound);
}

void Car::Draw()
{
	carSprite.DrawSprite((int)carState, Position, Mirror, SCALEFACTOR, WHITE);
}

float Car::Update(float curvature)
{
	KeyboardHandler(curvature);
	UpdateCarState(curvature);
	UpdateCarRectangle();
	UpdateEngineSound();
	return Speed;
}

int Car::GetSpeed()
{
	return Speed;
}

void Car::KeyboardHandler(float curvature)
{
	if (IsKeyDown(KEY_UP))
		Speed += ACCELERATION;
	else
		Speed -= DECELERATION;
	
	if (IsKeyDown(KEY_DOWN))
		Speed -= 0.5 * ACCELERATION;

	if (Speed >= TOPSPEED)
		Speed = TOPSPEED;
	if (Speed < MINSPEED)
		Speed = MINSPEED;


	if (IsKeyDown(KEY_LEFT))
		Position.x -= Speed * TURNINGSPEED;
	else if (IsKeyDown(KEY_RIGHT))
		Position.x += Speed * TURNINGSPEED;
	
	Position.x -= curvature * Speed * CURVATUREEFFECT;
}

void Car::UpdateCarRectangle()
{
	CarRectangle.y = Position.y - ( CAROFFSETY / 4 );
	CarRectangle.x = Position.x - ( CAROFFSETX / 1.2 );
}

void Car::UpdateEngineSound()
{
	float normalizedSpeed = Speed / (float)TOPSPEED;
	float pitch = 0.8f + normalizedSpeed * 0.8f;     
	float volume = 0.1f + normalizedSpeed * 0.1f;    

	SetSoundPitch(EngineSound, pitch);
	SetSoundVolume(EngineSound, volume);
	if (!IsSoundPlaying(EngineSound))
		PlaySound(EngineSound);

	if (IsKeyDown(KEY_DOWN) && Speed > 20)
	{
		SetSoundVolume(BreakSound, 0.5f);
		PlaySound(BreakSound);
	}
}

void Car::UpdateCarState(float curvature)
{
	if (Speed == 0)
		return;
	if (Globals::LIGHTTURNLEFT < curvature && curvature < Globals::LIGHTTURNRIGHT)
	{
		Mirror = false;
		if (IsKeyDown(KEY_DOWN) && Speed > 2)
			carState = CarSateEnum::BREAK;
		else
			carState = CarSateEnum::FOWARD;
	}
	if (curvature < Globals::LIGHTTURNLEFT) {
		carState = CarSateEnum::LIGHTTURN;
		Mirror = false;
	}

	if (curvature < Globals::TURNLEFT) {
		carState = CarSateEnum::TURN;
		Mirror = false;
	}

	if (curvature > Globals::LIGHTTURNRIGHT)
	{
		carState = CarSateEnum::LIGHTTURN;
		Mirror = true;
	}

	if (curvature > Globals::TURNRIGHT)
	{
		carState = CarSateEnum::TURN;
		Mirror = true;
	}
}

void Car::OnCrash()
{
	StopSound(EngineSound);
	PlaySound(BreakSound);
	PlaySound(CrashSound);
	IsCrashed = true;
}

bool Car::IsCrash()
{
	return IsCrashed;
}

Vector2 Car::GetPosition()
{
	return Position;
}

Rectangle Car::GetRectangle()
{
	return CarRectangle;
}
