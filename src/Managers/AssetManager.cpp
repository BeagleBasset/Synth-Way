#include "AssetManager.hpp"

AssetManager::AssetManager(Road& road, Car& player)
	: road(road), player(player)
{
	lamps.reserve(10);
    billboards.reserve(10);
}

AssetManager::~AssetManager() {}

void AssetManager::Update()
{
	float deltaDistance = player.GetSpeed() * GetFrameTime();
    static float distanceSinceLastLamp      = 0.0f;
    static float distanceSinceLastBillboard = 0.0f;
    distanceSinceLastLamp += deltaDistance;
    distanceSinceLastBillboard += deltaDistance;

    if (distanceSinceLastLamp >= LAMP_SPACING) {
        SpawnLamp();
        distanceSinceLastLamp -= LAMP_SPACING;
    }

    if (distanceSinceLastBillboard >= BILLBOARD_SPACING) {
        SpawnBillboard();
        distanceSinceLastBillboard -= BILLBOARD_SPACING;
    }

    for (auto& lamp : lamps)
		lamp->Update(player.GetSpeed(), road);

	for (auto& bb : billboards)
		bb->Update(player.GetSpeed(), road);

	HandleCollisions();
    CleanupOffscreenAssets();
}

void AssetManager::Draw()
{
    for (auto& lamp : lamps) {
        if (lamp->GetPosition().y > (Globals::HORIZON - 16))
            lamp->Draw();
    }
    
    for (auto& bb : billboards) {
		if (bb->GetPosition().y > (Globals::HORIZON - 50))
            bb->Draw();
    }
}

void AssetManager::SpawnLamp()
{
	bool isBlinking = GetRandomValue(0, 4) == 0;
    bool static isLeftSide = true;
	isLeftSide = !isLeftSide;
	float posY = Globals::HORIZON - 100;
	float posX = road.GetRoadsideX(posY, isLeftSide, 0.000000005f);
	lamps.push_back(std::make_unique<RoadsideLamp>(Vector2{ posX, posY }, isLeftSide, isBlinking));
}

void AssetManager::SpawnBillboard()
{
    bool isLeftSide = GetRandomValue(0, 1) == 0;
    float offsetMultiplier = static_cast<float>(GetRandomValue(4, 6));
    float posY = Globals::HORIZON - 100;
    float posX = road.GetRoadsideX(posY, isLeftSide, offsetMultiplier);
	billboards.push_back(std::make_unique<Billboard>(Vector2{ posX, posY }, isLeftSide, offsetMultiplier));
    
}

void AssetManager::CleanupOffscreenAssets()
{
    lamps.erase(std::remove_if(lamps.begin(), lamps.end(),
        [](const std::unique_ptr<RoadsideLamp>& l)
        {
            return l->GetPosition().y > Globals::SCREENHEIGHT;
        }),
        lamps.end());

    billboards.erase(std::remove_if(billboards.begin(), billboards.end(),
        [](const std::unique_ptr<Billboard>& b)
        {
            return b->GetPosition().y > Globals::SCREENHEIGHT;
        }),
        billboards.end());
}

void AssetManager::HandleCollisions()
{
    Rectangle playerRect = player.GetRectangle();
    for (auto& lamp : lamps)
    {
        Rectangle lampRect = lamp->GetRectangle();
        if (CheckCollisionRecs(playerRect, lampRect))
        {
            player.OnCrash();
        }
    }
    for (auto& bb : billboards)
    {
        Rectangle bbRect = bb->GetRectangle();
        if (CheckCollisionRecs(playerRect, bbRect))
        {
            player.OnCrash();
        }
    }
}