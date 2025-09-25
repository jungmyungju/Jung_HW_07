#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "PawnCharacter.generated.h"

UCLASS()
class GAME_C_07_API APawnCharacter : public APawn
{
    GENERATED_BODY()

public:
    APawnCharacter();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    class UCapsuleComponent* CapsuleComp;
    UPROPERTY(VisibleAnywhere, Category = "Components")
    class USkeletalMeshComponent* MeshComp;
    UPROPERTY(VisibleAnywhere, Category = "Components")
    class USpringArmComponent* SpringArmComp;
    UPROPERTY(VisibleAnywhere, Category = "Components")
    class UCameraComponent* CameraComp;
    UPROPERTY(EditAnywhere, Category = "Input")
    class UInputMappingContext* InputMapping;

    UPROPERTY(EditAnywhere, Category = "Input")
    class UInputAction* MoveAction;

    UPROPERTY(EditAnywhere, Category = "Input")
    class UInputAction* LookAction;

private:
    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);

    FVector CurrentInputVector;
    FRotator CurrentRotationInput;

    UPROPERTY(EditAnywhere, Category = "Movement")
    float MoveSpeed = 300.f;

    UPROPERTY(EditAnywhere, Category = "Movement")
    float LookSensitivity = 100.f;
};
