// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TileSpawner.generated.h"

class AGroundTile;

UCLASS()
class GARBAGERUNNER_API ATileSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	ATileSpawner();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	// ==================== TILE SETTINGS ====================
	/** Class tile yang akan di-spawn */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tile Spawning")
	TSubclassOf<AGroundTile> TileClass;

	/** Jumlah tile yang di-spawn di awal game */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tile Spawning")
	int32 InitialTileCount = 5;

	/** Maksimum tile yang ada di world sekaligus */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tile Spawning")
	int32 MaxTilesInWorld = 8;

	// ==================== RUNTIME VARIABLES ====================
protected:
	/** Lokasi spawn untuk tile berikutnya */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tile Spawning|Runtime")
	FVector NextSpawnLocation;

	/** Rotasi spawn untuk tile berikutnya */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tile Spawning|Runtime")
	FRotator NextSpawnRotation;

	/** Array tile yang sudah di-spawn */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tile Spawning|Runtime")
	TArray<AGroundTile*> SpawnedTiles;

	/** Counter jumlah tile yang sudah di-spawn (untuk difficulty progression) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tile Spawning|Runtime")
	int32 TotalTilesSpawned = 0;

	// ==================== FUNCTIONS ====================
public:
	/** Spawn a new tile at the next spawn location */
	UFUNCTION(BlueprintCallable, Category = "Tile Spawning")
	void SpawnTile();

	/** Clean up old tiles that are behind the player */
	UFUNCTION(BlueprintCallable, Category = "Tile Spawning")
	void CleanupOldTiles();

	/** Get current number of spawned tiles */
	UFUNCTION(BlueprintPure, Category = "Tile Spawning")
	int32 GetSpawnedTileCount() const { return SpawnedTiles.Num(); }

	/** Get total tiles spawned (for difficulty) */
	UFUNCTION(BlueprintPure, Category = "Tile Spawning")
	int32 GetTotalTilesSpawned() const { return TotalTilesSpawned; }

protected:
	/** Spawn initial tiles when game starts */
	void SpawnInitialTiles();
};
