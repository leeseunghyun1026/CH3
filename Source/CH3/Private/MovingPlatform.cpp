#include "MovingPlatform.h"

AMovingPlatform::AMovingPlatform()
{
    PrimaryActorTick.bCanEverTick = true;

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    SetRootComponent(MeshComp);
}

void AMovingPlatform::BeginPlay()
{
    Super::BeginPlay();

    StartLocation = GetActorLocation(); // 기준점 저장
}

void AMovingPlatform::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    float DistanceThisFrame = MoveSpeed * DeltaTime;
    CurrentOffset += DistanceThisFrame * MoveDirection;

    // 범위를 넘으면 방향 반전 + 클램프
    if (FMath::Abs(CurrentOffset) >= MaxRange)
    {
        CurrentOffset = FMath::Clamp(CurrentOffset, -MaxRange, MaxRange);
        MoveDirection *= -1.f;
    }

    FVector NewLocation = StartLocation + MoveAxis.GetSafeNormal() * CurrentOffset;
    SetActorLocation(NewLocation);
}