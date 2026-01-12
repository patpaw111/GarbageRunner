// Fill out your copyright notice in the Description page of Project Settings.

#include "Obstacle.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "RunnerCharacter.h"

AObstacle::AObstacle()
{
	PrimaryActorTick.bCanEverTick = false; // Obstacle tidak perlu tick

	// Create scene root
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	// Create obstacle mesh
	ObstacleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ObstacleMesh"));
	ObstacleMesh->SetupAttachment(SceneRoot);
	ObstacleMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
	// Note: Mesh will be assigned in Blueprint

	// Create collision box
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	CollisionBox->SetupAttachment(SceneRoot);
	CollisionBox->SetBoxExtent(FVector(50.0f, 50.0f, 100.0f)); // Default size
	CollisionBox->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f)); // Raised for character height
	CollisionBox->SetCollisionProfileName(TEXT("Trigger"));
	CollisionBox->SetGenerateOverlapEvents(true);
}

void AObstacle::BeginPlay()
{
	Super::BeginPlay();

	// Bind overlap event
	if (CollisionBox)
	{
		CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AObstacle::OnPlayerOverlap);
	}
}

void AObstacle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AObstacle::OnPlayerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	// Check if it's the player
	ARunnerCharacter* Player = Cast<ARunnerCharacter>(OtherActor);
	if (!Player) return;

	// Skip if player is already dead
	if (Player->IsDead()) return;

	UE_LOG(LogTemp, Warning, TEXT("Obstacle: Player hit an obstacle!"));

	if (bInstantKill)
	{
		// Kill the player
		Player->Die();
	}
	else
	{
		// TODO: Apply damage instead of instant kill
		// Player->TakeDamage(Damage);
	}
}
