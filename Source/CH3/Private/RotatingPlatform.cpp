#include "RotatingPlatform.h"

ARotatingPlatform::ARotatingPlatform()
{
    PrimaryActorTick.bCanEverTick = true;

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    SetRootComponent(MeshComp);
}

void ARotatingPlatform::BeginPlay()
{
    Super::BeginPlay();

    if (bUseLifeTimer)
    {
        GetWorld()->GetTimerManager().SetTimer(
            DestroyTimerHandle,
            this,
            &ARotatingPlatform::DestroyPlatform,
            LifeTime,
            false
        );
    }
}

void ARotatingPlatform::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    FRotator DeltaRotation(
        RotationAxis.Y * RotationSpeed * DeltaTime,
        RotationAxis.Z * RotationSpeed * DeltaTime,
        RotationAxis.X * RotationSpeed * DeltaTime
    );

    AddActorLocalRotation(DeltaRotation);
}

void ARotatingPlatform::DestroyPlatform()
{
    Destroy();
}