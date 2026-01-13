#include "Game/Public/Actors/RockSpawner.h"
#include "Game/Public/Actors/Rock.h"
#include <random>


RockSpawner::RockSpawner(float spawnInterval, float screenWidth, float screenHeight)
    : mSpawnInterval(spawnInterval)
    , mScreenWidth(screenWidth)
    , mScreenHeight(screenHeight)
    , mSpawnTimer(0.0f)
{
}

void RockSpawner::BeginPlay()
{
    Actor::BeginPlay();
    mSpawnTimer = 0.0f;
}

void RockSpawner::Tick(float deltaSeconds)
{
    Actor::Tick(deltaSeconds);

    mSpawnTimer += deltaSeconds;
    if (mSpawnTimer >= mSpawnInterval)
    {
        SpawnRock();
        mSpawnTimer = 0.0f;
    }
}

void RockSpawner::SpawnRock()
{
    // Use static random generator for consistent randomness
    static std::random_device rd;
    static std::mt19937 gen(rd());

    // Random position within screen boundaries
    std::uniform_real_distribution<float> xDist(0.0f, mScreenWidth);
    std::uniform_real_distribution<float> yDist(0.0f, mScreenHeight);

    float xPos = xDist(gen);
    float yPos = yDist(gen);

    // Fixed velocity
    float velocityX = 1.0f;
    float velocityY = -1.0f;  

    // Fixed radius
    float rockRadius = 10.0f;

    // Brown color 
    exColor rockColor = {
        static_cast<unsigned char>(165),
        static_cast<unsigned char>(42),
        static_cast<unsigned char>(42),
        255
    };

    auto rock = std::make_shared<Actor>();
    rock->AddComponentOfType<TransformComponent>(exVector2(xPos, yPos));
    rock->AddComponentOfType<CircleRenderComponent>(rockRadius, rockColor, exVector2(0.0f, 0.0f));
    rock->AddComponentOfType<CircleColliderComponent>(rockRadius, exVector2(velocityX, velocityY), false);
    // Add the rock to the list
    mRocks.push_back(rock);
}