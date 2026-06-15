#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "MyPawn.generated.h"

UCLASS()
class MYPROJECT4_API AMyPawn : public APawn
{
	GENERATED_BODY()

public:
	AMyPawn();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Move")
	TObjectPtr<class UInputMappingContext> IMCPawn;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Move")
	TObjectPtr<class UInputAction> IAMove;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Move")
	TObjectPtr<class UInputAction> IALook;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	TObjectPtr<class UCapsuleComponent> CapsuleComp;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	TObjectPtr<class USkeletalMeshComponent> SkeletalMeshComp;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	TObjectPtr<class USpringArmComponent> SpringArmComp;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	TObjectPtr<class UCameraComponent> CameraComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Move")
	float MoveSpeed;
	UPROPERTY(EditAnywhere, Category = "Move")
	float LookSensitivity;
	float CurrentPitch = 0.0f;
	

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void PawnMove(const struct FInputActionValue& Value);
	void PawnLook(const struct FInputActionValue& Value);
};
