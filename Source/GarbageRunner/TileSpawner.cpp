// Fill out your copyright notice in the Description page of Project Settings.

#include "TileSpawner.h"
#include "GroundTile.h"

ATileSpawner::ATileSpawner()
{
	PrimaryActorTick.bCanEverTick = false; // Tidak perlu tick
}

void ATileSpawner::BeginPlay()
{
	Super::BeginPlay();

	// Set initial spawn location to this actor's location
	NextSpawnLocation = GetActorLocation();
	NextSpawnRotation = GetActorRotation();

	// Spawn initial tiles
	SpawnInitialTiles();
}

void ATileSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ATileSpawner::SpawnInitialTiles()
{
	// Spawn beberapa tile di awal untuk membuat "runway" awal
	for (int32 i = 0; i < InitialTileCount; i++)
	{
		SpawnTile();
	}

	UE_LOG(LogTemp, Log, TEXT("TileSpawner: Spawned %d initial tiles"), InitialTileCount);
}

void ATileSpawner::SpawnTile()
{
	// Check if TileClass is set
	if (!TileClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("TileSpawner: TileClass is not set!"));
		return;
	}

	// Spawn parameters
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// Spawn the tile
	AGroundTile* NewTile = GetWorld()->SpawnActor<AGroundTile>(
		TileClass,
		NextSpawnLocation,
		NextSpawnRotation,
		SpawnParams
	);

	if (NewTile)
	{
		// Add to array
		SpawnedTiles.Add(NewTile);
		TotalTilesSpawned++;

		// Update next spawn location from the new tile's spawn point
		NextSpawnLocation = NewTile->GetNextSpawnPointLocation();
		NextSpawnRotation = NewTile->GetNextSpawnPointRotation();

		UE_LOG(LogTemp, Log, TEXT("TileSpawner: Spawned tile #%d at %s"), 
			TotalTilesSpawned, *NextSpawnLocation.ToString());
	}

	// Cleanup old tiles if we have too many
	CleanupOldTiles();
}

void ATileSpawner::CleanupOldTiles()
{
	// Remove tiles if we have more than max allowed
	while (SpawnedTiles.Num() > MaxTilesInWorld)
	{
		// Get the oldest tile (first in array)
		AGroundTile* OldTile = SpawnedTiles[0];
		
		// Remove from array
		SpawnedTiles.RemoveAt(0);

		// Destroy the tile
		if (OldTile)
		{
			OldTile->DestroyTile();
			UE_LOG(LogTemp, Log, TEXT("TileSpawner: Destroyed old tile. Remaining: %d"), SpawnedTiles.Num());
		}
	}
}
