#include "PuzzleSpawner.h"
#include "RotatingPlatform.h"
#include "MovingPlatform.h"

APuzzleSpawner::APuzzleSpawner()
{
    PrimaryActorTick.bCanEverTick = false; // 스폰 전용, Tick 불필요
}

void APuzzleSpawner::BeginPlay()
{
    Super::BeginPlay();
    SpawnRandomPlatforms();
}

void APuzzleSpawner::SpawnRandomPlatforms()
{
    if (!RotatingPlatformClass || !MovingPlatformClass)
    {
        return;
    }

    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    for (int32 i = 0; i < SpawnCount; ++i)
    {
        FVector RandomLocation = GetActorLocation() + FVector(
            FMath::RandRange(-SpawnRadius, SpawnRadius),
            FMath::RandRange(-SpawnRadius, SpawnRadius),
            0.f
        );

        FRotator RandomRotation(0.f, FMath::RandRange(0.f, 360.f), 0.f);

        if (FMath::RandBool())
        {
            ARotatingPlatform* NewPlatform = World->SpawnActor<ARotatingPlatform>(
                RotatingPlatformClass, RandomLocation, RandomRotation);

            if (NewPlatform)
            {
                NewPlatform->RotationSpeed = FMath::RandRange(30.f, 180.f);
            }
        }
        else
        {
            AMovingPlatform* NewPlatform = World->SpawnActor<AMovingPlatform>(
                MovingPlatformClass, RandomLocation, RandomRotation);

            if (NewPlatform)
            {
                NewPlatform->MoveSpeed = FMath::RandRange(50.f, 200.f);
                NewPlatform->MaxRange = FMath::RandRange(100.f, 400.f);
            }
        }
    }
}