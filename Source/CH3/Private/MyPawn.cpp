#include "MyPawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

    AMyPawn::AMyPawn()
    {
        PrimaryActorTick.bCanEverTick = true;

        // 1. 루트 = 충돌 컴포넌트
        CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
        CapsuleComp->InitCapsuleSize(34.f, 88.f);
        CapsuleComp->SetSimulatePhysics(false);
        RootComponent = CapsuleComp;

        // 2. 메쉬 부착
        MeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MeshComp"));
        MeshComp->SetupAttachment(RootComponent);
        MeshComp->SetSimulatePhysics(false);
        MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision); // 충돌은 캡슐이 담당

        // 3. 스프링암 부착
        SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
        SpringArmComp->SetupAttachment(RootComponent);
        SpringArmComp->TargetArmLength = 300.f;
        SpringArmComp->bUsePawnControlRotation = false; // 우리가 직접 회전시킬 것이므로 false

        // 4. 카메라는 스프링암에 부착
        CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
        CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);

        // Pawn 자체가 컨트롤러 회전을 직접 쓰지 않도록
        bUseControllerRotationYaw = false;
        bUseControllerRotationPitch = false;
    };






   void AMyPawn::BeginPlay()
    {
        Super::BeginPlay();

        if (APlayerController* PC = Cast<APlayerController>(GetController()))
        {
            if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
                ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
            {
                if (DefaultMappingContext)
                {
                    Subsystem->AddMappingContext(DefaultMappingContext, 0);
                }
            }
        }
    }




void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyPawn::Move);
        EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyPawn::Look);
    }

}

void AMyPawn::Move(const FInputActionValue& Value)
{
    const FVector2D MoveInput = Value.Get<FVector2D>();

    // Forward/Right는 액터 자신의 로컬 축을 사용
    const FVector DeltaLocation =
        (FVector::ForwardVector * MoveInput.Y + FVector::RightVector * MoveInput.X)
        * MoveSpeed * GetWorld()->GetDeltaSeconds();

    AddActorLocalOffset(DeltaLocation, true); // true = Sweep(충돌 감지 유지)
}

void AMyPawn::Look(const FInputActionValue& Value)
{
    const FVector2D LookInput = Value.Get<FVector2D>();
    const float DeltaTime = GetWorld()->GetDeltaSeconds();

    // Yaw(좌우) 회전
    const FRotator YawRotation(0.f, LookInput.X * LookSpeed * DeltaTime, 0.f);
    AddActorLocalRotation(YawRotation);

    // Pitch(상하) 회전 - 카메라(스프링암)만 회전시키는 걸 권장
    const float NewPitch = FMath::Clamp(
        SpringArmComp->GetRelativeRotation().Pitch - LookInput.Y * LookSpeed * DeltaTime,
        -80.f, 80.f);
    SpringArmComp->SetRelativeRotation(FRotator(NewPitch, 0.f, 0.f));
}


