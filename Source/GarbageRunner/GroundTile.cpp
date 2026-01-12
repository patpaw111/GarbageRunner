// Fill out your copyright notice in the Description page of Project Settings.

#include "GroundTile.h"
#include "Components/BoxComponent.h"
#include "Components/ArrowComponent.h"
#include "Components/StaticMeshComponent.h"
#include "TileSpawner.h"
#include "RunnerCharacter.h"
#include "Kismet/GameplayStatics.h"

AGroundTile::AGroundTile()
{
	PrimaryActorTick.bCanEverTick = false; // Tidak perlu tick untuk tile

	// Create Scene Root
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	// Create Floor Mesh
	FloorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FloorMesh"));
	FloorMesh->SetupAttachment(SceneRoot);
	FloorMesh->SetRelativeLocation(FVector(TileLength / 2.0f, 0.0f, 0.0f)); // Center the mesh
	FloorMesh->SetRelativeScale3D(FVector(20.0f, 10.0f, 1.0f)); // Scale for floor size

	// Create Left Wall (optional visual boundary)
	LeftWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftWall"));
	LeftWall->SetupAttachment(SceneRoot);
	LeftWall->SetRelativeLocation(FVector(TileLength / 2.0f, -TileWidth / 2.0f, 100.0f));
	LeftWall->SetRelativeScale3D(FVector(20.0f, 0.2f, 2.0f));

	// Create Right Wall (optional visual boundary)
	RightWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightWall"));
	RightWall->SetupAttachment(SceneRoot);
	RightWall->SetRelativeLocation(FVector(TileLength / 2.0f, TileWidth / 2.0f, 100.0f));
	RightWall->SetRelativeScale3D(FVector(20.0f, 0.2f, 2.0f));

	// Create Spawn Trigger (near the end of the tile)
	SpawnTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawnTrigger"));
	SpawnTrigger->SetupAttachment(SceneRoot);
	SpawnTrigger->SetRelativeLocation(FVector(TileLength * 0.7f, 0.0f, 100.0f)); // 70% into tile
	SpawnTrigger->SetBoxExtent(FVector(100.0f, TileWidth / 2.0f, 200.0f));
	SpawnTrigger->SetCollisionProfileName(TEXT("Trigger"));
	SpawnTrigger->SetGenerateOverlapEvents(true);

	// Create Arrow for Next Spawn Point
	NextSpawnPoint = CreateDefaultSubobject<UArrowComponent>(TEXT("NextSpawnPoint"));
	NextSpawnPoint->SetupAttachment(SceneRoot);
	NextSpawnPoint->SetRelativeLocation(FVector(TileLength, 0.0f, 0.0f)); // End of tile
	NextSpawnPoint->SetRelativeRotation(FRotator(0.0f, 0.0f, 0.0f));
	NextSpawnPoint->ArrowColor = FColor::Green;
	NextSpawnPoint->ArrowSize = 2.0f;
}

void AGroundTile::BeginPlay()
{
	Super::BeginPlay();

	// Bind overlap event
	if (SpawnTrigger)
	{
		SpawnTrigger->OnComponentBeginOverlap.AddDynamic(this, &AGroundTile::OnSpawnTriggerOverlap);
	}

	// Spawn obstacles and coins when tile is created
	SpawnObstacles();
	SpawnCoins();
}

void AGroundTile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AGroundTile::OnSpawnTriggerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	// Only trigger once
	if (bHasTriggeredSpawn) return;

	// Check if it's the player
	ARunnerCharacter* Player = Cast<ARunnerCharacter>(OtherActor);
	if (!Player) return;

	bHasTriggeredSpawn = true;

	// Find the TileSpawner and tell it to spawn a new tile
	ATileSpawner* Spawner = Cast<ATileSpawner>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ATileSpawner::StaticClass())
	);

	if (Spawner)
	{
		Spawner->SpawnTile();
	}
}

void AGroundTile::SpawnObstacles()
{
	// Skip if no obstacle classes defined
	if (ObstacleClasses.Num() == 0) return;

	// Random chance to spawn obstacles
	if (FMath::FRand() > ObstacleSpawnChance) return;

	// Determine how many obstacles to spawn
	int32 NumObstacles = FMath::RandRange(1, MaxObstaclesPerTile);

	// Track which lanes are used to avoid overlapping obstacles
	TArray<int32> UsedLanes;

	for (int32 i = 0; i < NumObstacles; i++)
	{
		// Pick a random lane that hasn't been used
		int32 Lane;
		int32 Attempts = 0;
		do
		{
			Lane = FMath::RandRange(-1, 1); // -1, 0, or 1
			Attempts++;
		} while (UsedLanes.Contains(Lane) && Attempts < 10);

		if (UsedLanes.Contains(Lane)) continue; // All lanes used

		UsedLanes.Add(Lane);

		// Pick a random obstacle class
		int32 ObstacleIndex = FMath::RandRange(0, ObstacleClasses.Num() - 1);
		TSubclassOf<AActor> ObstacleClass = ObstacleClasses[ObstacleIndex];

		if (!ObstacleClass) continue;

		// Calculate spawn position
		// Random X position along the tile (avoid spawning too close to start or end)
		float SpawnX = FMath::RandRange(TileLength * 0.2f, TileLength * 0.8f);
		float SpawnY = Lane * LaneDistance;
		float SpawnZ = ObstacleSpawnHeight;

		FVector SpawnLocation = GetActorLocation() + FVector(SpawnX, SpawnY, SpawnZ);
		FRotator SpawnRotation = FRotator::ZeroRotator;

		// Spawn the obstacle
		GetWorld()->SpawnActor<AActor>(ObstacleClass, SpawnLocation, SpawnRotation);
	}
}

void AGroundTile::SpawnCoins()
{
	// Skip if no coin classes defined
	if (CoinClasses.Num() == 0) return;

	// Random chance to spawn coins
	if (FMath::FRand() > CoinSpawnChance) return;

	// Pick a random lane
	int32 Lane = FMath::RandRange(-1, 1);

	// Pick a random coin class
	int32 CoinIndex = FMath::RandRange(0, CoinClasses.Num() - 1);
	TSubclassOf<AActor> CoinClass = CoinClasses[CoinIndex];

	if (!CoinClass) return;

	// Spawn multiple coins in a row
	int32 NumCoins = FMath::RandRange(3, 7);
	float StartX = FMath::RandRange(TileLength * 0.1f, TileLength * 0.4f);
	float CoinSpacing = 150.0f;

	for (int32 i = 0; i < NumCoins; i++)
	{
		float SpawnX = StartX + (i * CoinSpacing);
		float SpawnY = Lane * LaneDistance;
		float SpawnZ = CoinSpawnHeight;

		FVector SpawnLocation = GetActorLocation() + FVector(SpawnX, SpawnY, SpawnZ);
		FRotator SpawnRotation = FRotator::ZeroRotator;

		// Spawn the coin
		GetWorld()->SpawnActor<AActor>(CoinClass, SpawnLocation, SpawnRotation);
	}
}

FVector AGroundTile::GetNextSpawnPointLocation() const
{
	if (NextSpawnPoint)
	{
		return NextSpawnPoint->GetComponentLocation();
	}
	return GetActorLocation() + FVector(TileLength, 0.0f, 0.0f);
}

FRotator AGroundTile::GetNextSpawnPointRotation() const
{
	if (NextSpawnPoint)
	{
		return NextSpawnPoint->GetComponentRotation();
	}
	return GetActorRotation();
}

void AGroundTile::DestroyTile()
{
	// Destroy this tile
	Destroy();
}
