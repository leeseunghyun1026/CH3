#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RotatingPlatform.generated.h"

UCLASS()
class CH3_API ARotatingPlatform : public AActor
{
    GENERATED_BODY()

public:
    ARotatingPlatform();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* MeshComp;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rotation")
    float RotationSpeed = 90.f; // 초당 회전 각도(도)

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rotation")
    FVector RotationAxis = FVector(0.f, 0.f, 1.f); // 어느 축으로 돌지

    // ---- 도전 기능: 타이머로 일정 시간 후 사라짐 ----
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timer")
    bool bUseLifeTimer = true; // 스포너에서 끄고 켤 수 있게

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timer")
    float LifeTime = 5.f; // 몇 초 후 사라질지

private:
    FTimerHandle DestroyTimerHandle;

    void DestroyPlatform();
};