// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Obstacle.generated.h"

class UStaticMeshComponent;
class UBoxComponent;

UCLASS()
class GARBAGERUNNER_API AObstacle : public AActor
{
	GENERATED_BODY()
	
public:	
	AObstacle();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	// ==================== COMPONENTS ====================
protected:
	/** Root scene component */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* SceneRoot;

	/** Mesh visual obstacle */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* ObstacleMesh;

	/** Collision box untuk mendeteksi player */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* CollisionBox;

	// ==================== OBSTACLE SETTINGS ====================
	/** Apakah obstacle ini langsung membunuh player? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle Settings")
	bool bInstantKill = true;

	/** Damage yang diberikan (jika bInstantKill = false) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle Settings", meta = (EditCondition = "!bInstantKill"))
	float Damage = 1.0f;

	// ==================== FUNCTIONS ====================
	/** Called when player overlaps with this obstacle */
	UFUNCTION()
	void OnPlayerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);
};
