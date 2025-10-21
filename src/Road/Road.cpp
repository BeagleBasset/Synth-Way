#include "Road.hpp"

Road::Road()
{
}

Road::~Road()
{
}

void Road::DrawRoad(int speed)
{
	Distance += speed;
	SegmentDistance += speed;
	CalculateCurvature(speed);
	for (int height{ Globals::HORIZON }; height < Globals::SCREENHEIGHT; ++height) {
		CalculateRoadParameters(speed, height);
		for (int width{ 0 }; width < Globals::SCREENWIDTH; ++width)
			DrawPixels(width, height);
	}
}

void Road::CalculateCurvature(int speed)
{
	float curvediff{ 0 };
	if (SegmentDistance > SEGMENTLENGTH && isCurvGen) {
		TargetCurvature = GenerateCurvature();
		isCurvGen = false;
		SegmentDistance = 0;
	}
	else
	{
		isCurvGen = true;
	}
	if (speed != 0)
	curvediff = (TargetCurvature - Curvature) * CURVATURESMOOTHNESS;
	Curvature += curvediff;
}

void Road::CalculateRoadParameters(int speed, int height)
{
	Perspective = ((float)height - (Globals::SCREENHEIGHT / 2)) / Globals::SCREENHEIGHT;
	RoadWidth = INITIALROADWIDTH + Perspective * MAXROADWIDTH;
	ClipWidth = RoadWidth * CLIPWIDTHRATIO;
	RoadWidth *= ROADWIDTHSCALE;
	MiddlePoint = 0.5f + Curvature * powf((1.0f - Perspective), 3);
	CalculateBoundaries();
}

void Road::CalculateBoundaries()
{
	boundaries.leftGrass	= (int)((MiddlePoint - RoadWidth - ClipWidth) * Globals::SCREENWIDTH);
	boundaries.leftClip		= (int)((MiddlePoint - RoadWidth) * Globals::SCREENWIDTH);
	boundaries.rightClip	= (int)((MiddlePoint + RoadWidth) * Globals::SCREENWIDTH);
	boundaries.rightGrass	= (int)((MiddlePoint + RoadWidth + ClipWidth) * Globals::SCREENWIDTH);
	boundaries.firstLane	= (int)((MiddlePoint - (RoadWidth / 2)) * Globals::SCREENWIDTH);
	boundaries.secondLane	= (int)((MiddlePoint + (RoadWidth / 2)) * Globals::SCREENWIDTH);
}

ColoringStruct Road::GetColors()
{
	Color roadColor;
	Color grassColor;
	bool islane;
	float color = sinf(COLORFREQUENCY * powf(1.0f - Perspective, 3) + Distance * DISTANCECOLORMOD);
	if (color < 0.0f) {
		roadColor = ROADLIGHTCOLOR;
		grassColor = GRASSORANGE;
		islane = false;
	}
	else {
		roadColor = ROADDARKCOLOR;
		grassColor = GRASSPURPLE;
		islane = true;
	}
	ColoringStruct colors{ roadColor, grassColor, islane };
	return  colors;
}

void Road::DrawPixels(int width, int height)
{
	ColoringStruct colors = GetColors();
	if (width >= 0 && width < boundaries.leftGrass)
		DrawPixel(width, height, colors.grassColor);
	if (width >= boundaries.leftGrass && width < boundaries.leftClip)
		DrawPixel(width, height, YELLOW);
	if (width >= boundaries.leftClip && width < boundaries.rightClip)
		DrawPixel(width, height, colors.roadColor);
	if (width >= boundaries.rightClip && width < boundaries.rightGrass)
		DrawPixel(width, height, YELLOW);
	if (width >= boundaries.rightGrass && width < Globals::SCREENWIDTH)
		DrawPixel(width, height, colors.grassColor);
	if (width >= (MiddlePoint * Globals::SCREENWIDTH) && width < ((MiddlePoint + ClipWidth) * Globals::SCREENWIDTH))
		DrawPixel(width, height, LIGHTGRAY);

	if (colors.isLane) {
		if (width >= boundaries.firstLane && width < (boundaries.firstLane + ClipWidth))
			DrawPixel(width, height, LIGHTGRAY);
		if (width >= boundaries.secondLane && width < (boundaries.secondLane + ClipWidth))
			DrawPixel(width, height, LIGHTGRAY);

	}
}

float Road::GenerateCurvature()
{
	float randnum = GetRandomValue(-20, 20);
	float newCurvature = Curvature + ( randnum / 100);

	if (fabs(newCurvature - Curvature) > MaxCurvatureChange) {
		newCurvature = Curvature + (newCurvature > Curvature ? MaxCurvatureChange : -MaxCurvatureChange);
	}

	if (newCurvature > MAXCURVATURE)
		newCurvature = MAXCURVATURE;
	if (newCurvature < -MAXCURVATURE)
		newCurvature = -MAXCURVATURE;
	return newCurvature;
}

float Road::GetCurvature()
{
	return Curvature;
}

float Road::GetLaneCenter(float worldY, int laneIndex)
{
	float perspective = ((float)worldY - (Globals::SCREENHEIGHT / 2)) / Globals::SCREENHEIGHT;

	float roadWidth = INITIALROADWIDTH + perspective * MAXROADWIDTH;
	roadWidth *= ROADWIDTHSCALE;
	float clipWidth = roadWidth * CLIPWIDTHRATIO;

	float middle = 0.5f + Curvature * powf((1.0f - perspective), 3);

	float leftClip = (middle - roadWidth) * Globals::SCREENWIDTH;
	float rightClip = (middle + roadWidth) * Globals::SCREENWIDTH;

	float laneWidth = (rightClip - leftClip) / (float)LANECOUNT;

	float posX = leftClip + laneWidth * (laneIndex + 0.5f);

	return posX;
}

float Road::GetRoadsideX(float worldY, bool isLeftSide, float offsetMultiplier)
{

    int sideLaneIndex = isLeftSide ? -1 : LANECOUNT;
    float posX = GetLaneCenter(worldY, 0);          
    float clipWidth = (GetLaneCenter(worldY, LANECOUNT-1) - GetLaneCenter(worldY, 0)); 

    posX += offsetMultiplier * clipWidth * (isLeftSide ? -1 : 1);

    return posX;
}

float Road::GetDistance()
{
	return Distance;
}