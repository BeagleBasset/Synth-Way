/**
 * JMJ
 * 
 * AssetManager.hpp
 * -----------------
 * 
 * Manages roadside assets such as lamps and billboards in the racing game.
 * 
 * Responsibilities:
 * - Spawning lamps and billboards at appropriate intervals based on player's distance.
 * - Updating all roadside assets every frame (position, animation, etc.).
 * - Drawing visible assets to the screen.
 * - Handling collisions between the player car and roadside assets.
 * - Removing offscreen or no longer needed assets to free memory.
 *
 * Dependencies:
 * - raylib: for rendering, textures, and collision detection.
 * - Road: to get lane positions and roadside offsets.
 * - Car: to access player's position, speed, and collision rectangle.
 * - Billboard / RoadsideLamp: individual asset classes.
 * - Globals.hpp: game-wide constants for positions, dimensions, and screen metrics.
 *
 * Notes:
 * - Uses std::unique_ptr to automatically manage asset lifetimes.
 * - Limits memory usage by cleaning up offscreen assets.
 * - Maintains separate containers for lamps and billboards.
 * - Constants like LAMP_SPACING and BILLBOARD_SPACING control the density of roadside objects
*/

#pragma once
#include<raylib.h>
#include<memory>
#include<vector>

#include "Globals.hpp"
#include "Road/Road.hpp"
#include "Vehicles/Car.hpp"
#include "Road/Billboard.hpp"
#include "Road/RoadsideLamp.hpp"

class AssetManager
{
public:
    AssetManager(Road& road, Car& player);
    ~AssetManager();

    void Update();
    void Draw();
private:
    void SpawnLamp();
    void SpawnBillboard();
	void HandleCollisions();
    void CleanupOffscreenAssets();
private:
	// --References--
    Road& road;
    Car& player;

	// --Asset Containers--
    std::vector<std::unique_ptr<RoadsideLamp>> lamps;
    std::vector< std::unique_ptr<Billboard>> billboards;

	// --Constants for asset spawning--
    const float LAMP_SPACING{ 5.0f };
    const float BILLBOARD_SPACING{ 35.0f };
};

