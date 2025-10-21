/**
 * JMJ
 * 
 * Road.hpp
 * --------
 * 
 * Handles procedural road generation and rendering for the racing game.
 * 
 * Responsibilities:
 * - Generates the road geometry dynamically based on speed and curvature.
 * - Calculates lane centers, roadside positions, and overall road curvature.
 * - Draws the road with perspective, lane markings, and roadside coloring.
 * - Provides information for other systems like Car, TrafficManager, and AssetManager.
 *
 * Dependencies:
 * - raylib: for drawing pixels and handling colors.
 * - Globals.hpp: for screen dimensions, scaling factors, and other constants.
 * - RoadStructs.hpp: contains helper structures like Boundaries and ColoringStruct.
 *
 * Notes:
 * - Road is generated segment by segment using procedural algorithms.
 * - Curvature and target curvature are smoothed over time to create realistic turns.
 * - Supports multiple lanes (`LANECOUNT`) and calculates their center positions dynamically.
 * - Roadside X positions are provided for left/right offsets to spawn lamps or billboards.
 * - Coloring alternates for grass and road stripes to enhance visual depth and perspective.
 * - Perspective and clipping are applied to simulate 3D road effect on a 2D screen.
 * - Constants like SEGMENTLENGTH, ROADWIDTHSCALE, and CURVATURESMOOTHNESS control road shape and smoothness.
 * - Distance is tracked to calculate progress along the road.
 */

#pragma once
#include <raylib.h>
#include <algorithm>
#include <math.h>
#include <utility>

#include "Globals.hpp"
#include "RoadStructs.hpp"
class Road
{
public:
	Road();
	~Road();

	void DrawRoad(int speed);

	// --Getters--
	float GetCurvature();
	float GetLaneCenter(float worldY, int laneIndex);
	float GetRoadsideX(float worldY, bool isLeftSide, float offsetMultiplier);
	float GetDistance();
private:
	// --Calculation for the road generation--
	void CalculateRoadParameters(int speed, int height);
	void CalculateBoundaries();
	float GenerateCurvature();
	void CalculateCurvature(int speed);
	ColoringStruct GetColors();

	void DrawPixels(int width, int height);
private:
	// --Road Gen. Variables
	float Distance{ 0 };
	float SegmentDistance{ 10 };
	float RoadWidth{ 0 };
	float ClipWidth{ 0 };
	float Perspective{ 0 };
	float Curvature{ 0 };
	float TargetCurvature{ 0 };
	float MiddlePoint{ 0 };
	bool isCurvGen = true;
	Boundaries boundaries;

	// --Constants--
	const float MaxCurvatureChange{ 1.5f };
	const int SEGMENTLENGTH{ 200 };
	const float INITIALROADWIDTH	{ 0.1f };
	const float MAXROADWIDTH		{ 0.8f};
	const float ROADWIDTHSCALE		{ 0.85f };
	const float CLIPWIDTHRATIO		{ 0.02f };
	const float CURVATURESMOOTHNESS	{ 0.1f };
	const float COLORFREQUENCY		{ 20.0f };
	const float DISTANCECOLORMOD	{ 0.1f};
	const float MAXCURVATURE		{ 0.35f };
	const int LANECOUNT{ 4 };

	//Colors
	Color GRASSORANGE		= Color{ 250, 96, 94, 255 };
	Color GRASSPURPLE		= Color{ 245, 39, 100, 255 };
	Color ROADLIGHTCOLOR	= Color{ 13, 36, 81, 255 };
	Color ROADDARKCOLOR		= Color{ 14, 23, 64, 255 };
};

