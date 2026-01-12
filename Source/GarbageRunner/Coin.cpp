// Fill out your copyright notice in the Description page of Project Settings.

#include "Coin.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "RunnerCharacter.h"

ACoin::ACoin()
{
	PrimaryActorTick.bCanEverTick = true; // Need tick for rotation and bobbing

	// Create scene root
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	// Create coin mesh
	CoinMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CoinMesh"));
	CoinMesh->SetupAttachment(SceneRoot);
	CoinMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
	CoinMesh->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.1f)); // Flat coin shape
	CoinMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision); // No collision on mesh
	// Note: Mesh will be assigned in Blueprint

	// Create collision sphere
	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	CollisionSphere->SetupAttachment(SceneRoot);
	CollisionSphere->SetSphereRadius(50.0f);
	CollisionSphere->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
	CollisionSphere->SetCollisionProfileName(TEXT("Trigger"));
	CollisionSphere->SetGenerateOverlapEvents(true);
}

void ACoin::BeginPlay()
{
	Super::BeginPlay();

	// Save start Z for bobbing
	StartZ = GetActorLocation().Z;

	// Random start time for bobbing (so coins don't all bob in sync)
	TimeCounter = FMath::RandRange(0.0f, 2.0f * PI);

	// Bind overlap event
	if (CollisionSphere)
	{
		CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &ACoin::OnPlayerOverlap);
	}
}

void ACoin::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Rotate the coin
	if (CoinMesh)
	{
		FRotator NewRotation = CoinMesh->GetRelativeRotation();
		NewRotation.Yaw += RotationSpeed * DeltaTime;
		CoinMesh->SetRelativeRotation(NewRotation);
	}

	// Bobbing effect
	if (bEnableBobbing)
	{
		TimeCounter += DeltaTime * BobbingSpeed;
		float NewZ = StartZ + FMath::Sin(TimeCounter) * BobbingAmplitude;
		FVector CurrentLocation = GetActorLocation();
		SetActorLocation(FVector(CurrentLocation.X, CurrentLocation.Y, NewZ));
	}
}

void ACoin::OnPlayerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	// Check if it's the player
	ARunnerCharacter* Player = Cast<ARunnerCharacter>(OtherActor);
	if (!Player) return;

	// Skip if player is dead
	if (Player->IsDead()) return;

	// Collect the coin
	Collect();

	// Add coin to player
	Player->AddCoin(CoinValue);

	UE_LOG(LogTemp, Log, TEXT("Coin: Player collected %d coin(s)!"), CoinValue);
}

void ACoin::Collect()
{
	// TODO: Play collect sound
	// TODO: Play collect VFX (particle effect)

	// Destroy the coin
	Destroy();
}
