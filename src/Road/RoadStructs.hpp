/**
 * JMJ
 *
 * RoadStructs.hpp
 * ----------------
 *
 * Contains helper structures for road rendering and lane calculations.
 *
 * Responsibilities:
 * - Provides easy-to-use containers for road and grass colors per segment.
 * - Tracks lane positions and boundaries for road, clips, and roadside elements.
 *
 * Dependencies:
 * - raylib: for Color struct.
 *
 * Notes:
 * - ColoringStruct holds the colors for the road and grass and indicates if lane lines are present.
 * - Boundaries stores pixel positions for left/right grass, clip areas, and lane markers.
 * - These structs are used by the Road class for procedural generation and rendering.
 */

#pragma once
#include <raylib.h>

struct ColoringStruct {
	Color roadColor;
	Color grassColor;
	bool isLane;
};

struct Boundaries {
	int leftGrass{ 0 };
	int leftClip{ 0 };
	int rightClip{ 0 };
	int rightGrass{ 0 };
	int firstLane{ 0 };
	int secondLane{ 0 };
};