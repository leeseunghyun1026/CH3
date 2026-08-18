#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PuzzleSpawner.generated.h"

class ARotatingPlatform;
class AMovingPlatform;

UCLASS()
class CH3_API APuzzleSpawner : public AActor
{
    GENERATED_BODY()

public:
    APuzzleSpawner();

protected:
    virtual void BeginPlay() override;

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn")
    TSubclassOf<ARotatingPlatform> RotatingPlatformClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn")
    TSubclassOf<AMovingPlatform> MovingPlatformClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn")
    int32 SpawnCount = 5;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn")
    float SpawnRadius = 1000.f;

private:
    void SpawnRandomPlatforms();
};