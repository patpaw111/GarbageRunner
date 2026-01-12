// Fill out your copyright notice in the Description page of Project Settings.

#include "RunnerCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

ARunnerCharacter::ARunnerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Don't rotate character to camera direction
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->MaxWalkSpeed = RunSpeed;
	GetCharacterMovement()->JumpZVelocity = JumpHeight;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->GravityScale = 2.0f; // Faster fall for better game feel

	// Create Camera Boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 800.0f; // Camera distance behind player
	CameraBoom->SetRelativeRotation(FRotator(-20.0f, 0.0f, 0.0f)); // Look down slightly
	CameraBoom->bUsePawnControlRotation = false;
	CameraBoom->bDoCollisionTest = false; // Don't pull camera in on collision
	CameraBoom->bInheritPitch = false;
	CameraBoom->bInheritYaw = false;
	CameraBoom->bInheritRoll = false;

	// Create Follow Camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
}

void ARunnerCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Save starting position for distance calculation
	StartingXPosition = GetActorLocation().X;

	// Setup Enhanced Input
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}

	// Set initial rotation to face forward (positive X direction)
	SetActorRotation(FRotator(0.0f, 0.0f, 0.0f));
}

void ARunnerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Don't do anything if dead or game not started
	if (bIsDead || !bCanRun)
	{
		return;
	}

	// Auto-run forward (positive X direction)
	AddMovementInput(FVector(1.0f, 0.0f, 0.0f), 1.0f);

	// Smoothly move to target lane
	UpdateLanePosition(DeltaTime);

	// Update distance and score
	UpdateDistanceScore();
}

void ARunnerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Setup Enhanced Input bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Move Left
		if (MoveLeftAction)
		{
			EnhancedInputComponent->BindAction(MoveLeftAction, ETriggerEvent::Started, this, &ARunnerCharacter::OnMoveLeft);
		}

		// Move Right
		if (MoveRightAction)
		{
			EnhancedInputComponent->BindAction(MoveRightAction, ETriggerEvent::Started, this, &ARunnerCharacter::OnMoveRight);
		}

		// Jump (IA_JumpRunner)
		if (JumpRunnerAction)
		{
			EnhancedInputComponent->BindAction(JumpRunnerAction, ETriggerEvent::Started, this, &ARunnerCharacter::OnJump);
		}
	}
}

void ARunnerCharacter::OnMoveLeft(const FInputActionValue& Value)
{
	if (bIsDead) return;

	// Move to left lane if not already at leftmost
	if (CurrentLane > -1)
	{
		CurrentLane--;
		TargetLanePosition = CurrentLane * LaneDistance;
	}
}

void ARunnerCharacter::OnMoveRight(const FInputActionValue& Value)
{
	if (bIsDead) return;

	// Move to right lane if not already at rightmost
	if (CurrentLane < 1)
	{
		CurrentLane++;
		TargetLanePosition = CurrentLane * LaneDistance;
	}
}

void ARunnerCharacter::OnJump(const FInputActionValue& Value)
{
	if (bIsDead) return;

	// Only jump if on ground
	if (GetCharacterMovement()->IsMovingOnGround())
	{
		Jump();
	}
}

void ARunnerCharacter::UpdateLanePosition(float DeltaTime)
{
	// Get current location
	FVector CurrentLocation = GetActorLocation();

	// Smoothly interpolate Y position to target lane
	float NewY = FMath::FInterpTo(CurrentLocation.Y, TargetLanePosition, DeltaTime, LaneSwitchSpeed);

	// Apply new position
	SetActorLocation(FVector(CurrentLocation.X, NewY, CurrentLocation.Z));
}

void ARunnerCharacter::UpdateDistanceScore()
{
	// Calculate distance traveled
	float CurrentX = GetActorLocation().X;
	DistanceTraveled = (CurrentX - StartingXPosition) / 100.0f; // Convert to meters

	// Update score based on distance (1 point per meter)
	Score = FMath::FloorToInt(DistanceTraveled) + (CoinsCollected * 10); // Coins worth 10 points each
}

void ARunnerCharacter::AddScore(int32 Amount)
{
	Score += Amount;
}

void ARunnerCharacter::AddCoin(int32 Amount)
{
	CoinsCollected += Amount;
}

void ARunnerCharacter::Die()
{
	if (bIsDead) return;

	bIsDead = true;

	// Stop all movement
	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->DisableMovement();

	// Disable collision
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Log for debugging
	UE_LOG(LogTemp, Warning, TEXT("Player Died! Final Score: %d, Distance: %.2f m, Coins: %d"), Score, DistanceTraveled, CoinsCollected);

	// TODO: Show Game Over UI
	// TODO: Play death animation
}
