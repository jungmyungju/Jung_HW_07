#include "PawnCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "GameFramework/PlayerController.h"

APawnCharacter::APawnCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
    SetRootComponent(CapsuleComp);

    MeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MeshComp"));
    MeshComp->SetupAttachment(CapsuleComp);

    SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
    SpringArmComp->SetupAttachment(CapsuleComp);
    SpringArmComp->TargetArmLength = 300.f;
    SpringArmComp->bUsePawnControlRotation = false;

    CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
    CameraComp->SetupAttachment(SpringArmComp);
}

void APawnCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(InputMapping, 0);
        }

        PC->bShowMouseCursor = false;
        FInputModeGameOnly InputMode;
        PC->SetInputMode(InputMode);
    }
}

void APawnCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!CurrentInputVector.IsNearlyZero())
    {
        FVector MoveDelta = (GetActorForwardVector() * CurrentInputVector.X +
            GetActorRightVector() * CurrentInputVector.Y)
            * MoveSpeed * DeltaTime;
        AddActorLocalOffset(MoveDelta, true);
    }
    CurrentInputVector = FVector::ZeroVector;

    if (!CurrentRotationInput.IsNearlyZero())
    {
        FRotator ArmRot = SpringArmComp->GetRelativeRotation();

        ArmRot.Pitch = FMath::Clamp(ArmRot.Pitch + CurrentRotationInput.Pitch * DeltaTime * LookSensitivity, -80.f, 80.f);
        ArmRot.Yaw += CurrentRotationInput.Yaw * DeltaTime * LookSensitivity;

        SpringArmComp->SetRelativeRotation(ArmRot);
    }
    CurrentRotationInput = FRotator::ZeroRotator;
}

void APawnCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APawnCharacter::Move);
        EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &APawnCharacter::Look);
    }
}

void APawnCharacter::Move(const FInputActionValue& Value)
{
    FVector2D Input = Value.Get<FVector2D>();
    CurrentInputVector = FVector(Input.X, Input.Y, 0.f);
}

void APawnCharacter::Look(const FInputActionValue& Value)
{
    FVector2D Input = Value.Get<FVector2D>();

    CurrentRotationInput = FRotator(-Input.Y, Input.X, 0.f);
}
