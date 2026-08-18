#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingPlatform.generated.h"

UCLASS()
class CH3_API AMovingPlatform : public AActor  
{
    GENERATED_BODY()

public:
    AMovingPlatform();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* MeshComp;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float MoveSpeed = 100.f; // 초당 이동 거리(cm)

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float MaxRange = 300.f; // 왕복 범위

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    FVector MoveAxis = FVector(1.f, 0.f, 0.f); // 어느 방향으로 왕복할지

private:
    FVector StartLocation;
    float CurrentOffset = 0.f;
    float MoveDirection = 1.f; // 1 또는 -1
};