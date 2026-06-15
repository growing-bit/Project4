#include "MyPawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "GameFramework/PlayerController.h"

AMyPawn::AMyPawn()
	:
	IMCPawn(nullptr),
	IAMove(nullptr),
	IALook(nullptr)
{
	PrimaryActorTick.bCanEverTick = true;

	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
	SetRootComponent(CapsuleComp);
	CapsuleComp->SetSimulatePhysics(false);

	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComp"));
	SkeletalMeshComp->SetupAttachment(CapsuleComp);
	SkeletalMeshComp->SetSimulatePhysics(false);

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
	SpringArmComp->SetupAttachment(CapsuleComp);
	SpringArmComp->SocketOffset = FVector(0.0f, 0.0f, 30.0f);
	SpringArmComp->bUsePawnControlRotation = false;

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	CameraComp->SetupAttachment(SpringArmComp);
	CameraComp->bUsePawnControlRotation = false;

	MoveSpeed = 500.0f;
	LookSensitivity = 60.0f;
	CurrentPitch = 0.0f;
}

void AMyPawn::PawnMove(const FInputActionValue& Value)
{
	const FVector2D MoveInput = Value.Get<FVector2D>();

	if (MoveInput.IsNearlyZero())
	{
		return;
	}

	const float DeltaTime = GetWorld()->GetDeltaSeconds();

	FVector LocalMoveDirection = FVector(MoveInput.X, MoveInput.Y, 0.0f);

	if (!LocalMoveDirection.IsNearlyZero())
	{
		LocalMoveDirection.Normalize();
		AddActorLocalOffset(LocalMoveDirection * MoveSpeed * DeltaTime, true);
	}
}

void AMyPawn::PawnLook(const FInputActionValue& Value)
{
	const FVector2D LookValue = Value.Get<FVector2D>();

	if (LookValue.IsNearlyZero())
	{
		return;
	}

	const float DeltaTime = GetWorld()->GetDeltaSeconds();

	const float YawInput = LookValue.X * LookSensitivity * DeltaTime;
	const float PitchInput = LookValue.Y * LookSensitivity * DeltaTime;

	AddActorLocalRotation(FRotator(0.0f, YawInput, 0.0f));

	CurrentPitch = FMath::Clamp(CurrentPitch + PitchInput, -70.0f, 70.0f);

	if (SpringArmComp)
	{
		SpringArmComp->SetRelativeRotation(FRotator(CurrentPitch, 0.0f, 0.0f));
	}
}

void AMyPawn::BeginPlay()
{
	Super::BeginPlay();
	
	APlayerController* PlayerController = Cast<APlayerController>(GetController());

	if (PlayerController)
	{
		UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());

		if (Subsystem && IMCPawn)
		{
			Subsystem->AddMappingContext(IMCPawn, 0);
		}
	}
}

void AMyPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);

	if (EnhancedInputComponent)
	{
		if (IAMove)
		{
			EnhancedInputComponent->BindAction(IAMove, 
												ETriggerEvent::Triggered, 
												this, 
												&AMyPawn::PawnMove);
		}

		if (IALook)
		{
			EnhancedInputComponent->BindAction(IALook, 
												ETriggerEvent::Triggered, 
												this, 
												&AMyPawn::PawnLook);
		}
	}
}

