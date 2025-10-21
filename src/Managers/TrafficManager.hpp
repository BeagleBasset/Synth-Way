/**
 * JMJ
 *
 * TrafficManager.hpp
 * -----------------
 *
 * Manages AI traffic cars on the road during gameplay.
 *
 * Responsibilities:
 * - Spawns traffic cars at appropriate intervals and lanes.
 * - Updates all traffic cars each frame (position, speed, state, and scaling).
 * - Handles collisions between player and traffic cars.
 * - Removes offscreen cars to free memory and maintain performance.
 * - Draws all traffic cars to the screen with correct perspective and scaling.
 *
 * Dependencies:
 * - raylib: for Vector2, Rectangle, Color, and drawing functions.
 * - TrafficCar: individual AI car class with position, state, and sprite.
 * - Road: used to determine lane positions, road curvature, and roadside boundaries.
 * - Car: provides player reference for collision detection and speed influence.
 * - Globals.hpp: global constants like screen metrics, scaling, and lane info.
 *
 * Notes:
 * - Uses std::unique_ptr to automatically manage traffic car lifetimes.
 * - spawnTimer and spawnInterval control the density of traffic cars.
 * - DespawnOffscreenCars() ensures offscreen vehicles are removed to optimize memory.
 * - Traffic cars can move in the same direction as the player or be oncoming.
 * - Designed to integrate seamlessly with the main gameplay loop in PlayState.
 */

#pragma once
#include <raylib.h>
#include <memory>
#include <vector>
#include <algorithm>

#include "Globals.hpp"
#include "Vehicles/TrafficCar.hpp"
#include "Road/Road.hpp"
#include "Vehicles/Car.hpp"

class TrafficManager
{
public:
    TrafficManager(Road& road, Car& player);
    ~TrafficManager();

    void Update(float deltaTime);
    void Draw();
private:
    // --Traffic Car Methods--
    void SpawnTrafficCar();
    void DespawnOffscreenCars();

    void HandleCollisions();
private:
    std::vector<std::unique_ptr<TrafficCar>> trafficCars;
    Road& road;
    Car& player;

    float spawnTimer;
    float spawnInterval;
};

