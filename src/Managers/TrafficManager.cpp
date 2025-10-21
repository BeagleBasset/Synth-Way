#include "TrafficManager.hpp"


TrafficManager::TrafficManager(Road& road, Car& player)
    : road(road), player(player),
    spawnTimer(0.0f), spawnInterval(1.5f)
{
    trafficCars.reserve(10);
}

TrafficManager::~TrafficManager()
{

}

void TrafficManager::Update(float deltaTime)
{
    spawnTimer += deltaTime;

    if (spawnTimer >= spawnInterval)
    {
        SpawnTrafficCar();
        spawnTimer = 0.0f;
    }

    for (auto& car : trafficCars)
        car->Update(player.GetSpeed(), road);

    HandleCollisions();
    DespawnOffscreenCars();
}

void TrafficManager::Draw()
{
    for (auto& car : trafficCars) {
        if(car->GetPosition().y > Globals::HORIZON && car->GetPosition().y < Globals::SCREENHEIGHT)
            car->Draw();
    }
}

void TrafficManager::SpawnTrafficCar()
{
    int lane;
    bool oncoming = GetRandomValue(0, 1);
    if (oncoming) {
		lane = GetRandomValue(0, 1);
    }
    else {
		lane = GetRandomValue(2, 3);
    }
    float scale = GetRandomValue(25, 100) / 100.0f;

    float posY = Globals::HORIZON + 2;
    float posX = road.GetLaneCenter(posY, lane);

    const char* textureOptions[] = {
        Globals::TEXTURETRAFFICCARREDPATH,
        Globals::TEXTURETRAFFICCARGREENPATH,
        Globals::TEXTURETRAFFICCARYELLOWPATH,
        Globals::TEXTURETRAFFICCARWHITEPATH
    };

    const char* texture = textureOptions[GetRandomValue(0, 3)];

    float speed = GetRandomValue(1, 4);

    trafficCars.push_back(std::make_unique<TrafficCar>(
        texture,
        Vector2{ posX, posY },
        speed,
        oncoming,
        scale,
        lane
    ));
}


void TrafficManager::HandleCollisions()
{
    Rectangle playerRect = player.GetRectangle();

    for (auto& car : trafficCars)
    {
        if (CheckCollisionRecs(playerRect, car->GetRectangle()))
        {
            player.OnCrash();
        }
    }
}

void TrafficManager::DespawnOffscreenCars()
{
    trafficCars.erase(
        std::remove_if(trafficCars.begin(), trafficCars.end(),
            [](const std::unique_ptr<TrafficCar>& car)
            {
                float y = car->GetPosition().y;
                return (y < -100.0f || y > Globals::SCREENHEIGHT + 100.0f);
            }),
        trafficCars.end()
    );
}