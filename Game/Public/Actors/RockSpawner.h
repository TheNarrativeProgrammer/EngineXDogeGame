#pragma once

#include "Actor.h"
#include <memory>
#include <random>
#include <vector>
#include "Game/Public/GameCore/GameCore.h"
#include "Engine/Public/EngineTypes.h"

class Rock;

class RockSpawner : public Actor
{
public:
    RockSpawner() = delete;
    RockSpawner(float spawnInterval, float screenWidth, float screenHeight);

    virtual void BeginPlay() override;
    virtual void Tick(float deltaSeconds) override;

    // Spawn a rock at a random screen position with random velocity
    void SpawnRock();

private:

    float mSpawnTimer;
    float mSpawnInterval;

    const float mScreenWidth;
    const float mScreenHeight;

    // List to store rocks
    std::vector<std::shared_ptr<Actor>> mRocks;
};