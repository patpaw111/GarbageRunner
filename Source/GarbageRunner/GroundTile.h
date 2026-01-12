// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GroundTile.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class UBoxComponent;
class UArrowComponent;

UCLASS()
class GARBAGERUNNER_API AGroundTile : public AActor
{
	GENERATED_BODY()
	
public:	
	AGroundTile();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	// ==================== COMPONENTS ====================
protected:
	/** Root component */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* SceneRoot;

	/** Floor mesh - visual lantai */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* FloorMesh;

	/** Left wall mesh (optional) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* LeftWall;

	/** Right wall mesh (optional) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* RightWall;

	/** Trigger box - ketika player masuk, spawn tile baru */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* SpawnTrigger;

	/** Arrow menunjukkan spawn point untuk tile berikutnya */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UArrowComponent* NextSpawnPoint;

	// ==================== TILE SETTINGS ====================
	/** Panjang tile (seberapa jauh spawn point dari origin) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tile Settings")
	float TileLength = 2000.0f;

	/** Lebar tile */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tile Settings")
	float TileWidth = 1000.0f;

	// ==================== OBSTACLE SPAWNING ====================
	/** Array of obstacle classes yang bisa di-spawn */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle Spawning")
	TArray<TSubclassOf<AActor>> ObstacleClasses;

	/** Array of coin/collectible classes */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle Spawning")
	TArray<TSubclassOf<AActor>> CoinClasses;

	/** Chance untuk spawn obstacle (0.0 - 1.0) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle Spawning", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float ObstacleSpawnChance = 0.5f;

	/** Chance untuk spawn coin (0.0 - 1.0) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle Spawning", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float CoinSpawnChance = 0.7f;

	/** Jumlah maksimum obstacle per tile */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle Spawning")
	int32 MaxObstaclesPerTile = 2;

	/** Jarak antar lane (harus sama dengan RunnerCharacter) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle Spawning")
	float LaneDistance = 300.0f;

	/** Tinggi spawn obstacle dari lantai */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle Spawning")
	float ObstacleSpawnHeight = 50.0f;

	/** Tinggi spawn coin dari lantai */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle Spawning")
	float CoinSpawnHeight = 100.0f;

	/** Apakah sudah pernah trigger spawn? (untuk mencegah spawn berkali-kali) */
	bool bHasTriggeredSpawn = false;

	// ==================== FUNCTIONS ====================
	/** Called when something enters the spawn trigger */
	UFUNCTION()
	void OnSpawnTriggerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	/** Spawn obstacles on this tile */
	UFUNCTION(BlueprintCallable, Category = "Tile")
	void SpawnObstacles();

	/** Spawn coins on this tile */
	UFUNCTION(BlueprintCallable, Category = "Tile")
	void SpawnCoins();

public:
	/** Get spawn point location for next tile */
	UFUNCTION(BlueprintCallable, Category = "Tile")
	FVector GetNextSpawnPointLocation() const;

	/** Get spawn point rotation for next tile */
	UFUNCTION(BlueprintCallable, Category = "Tile")
	FRotator GetNextSpawnPointRotation() const;

	/** Destroy this tile (cleanup) */
	UFUNCTION(BlueprintCallable, Category = "Tile")
	void DestroyTile();
};
