// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Coin.generated.h"

class UStaticMeshComponent;
class USphereComponent;
class URotatingMovementComponent;

UCLASS()
class GARBAGERUNNER_API ACoin : public AActor
{
	GENERATED_BODY()
	
public:	
	ACoin();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	// ==================== COMPONENTS ====================
protected:
	/** Root scene component */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* SceneRoot;

	/** Mesh visual koin */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* CoinMesh;

	/** Collision sphere untuk mendeteksi player */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* CollisionSphere;

	// ==================== COIN SETTINGS ====================
	/** Nilai koin (berapa coin yang didapat) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coin Settings")
	int32 CoinValue = 1;

	/** Kecepatan rotasi koin (degrees per second) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coin Settings")
	float RotationSpeed = 180.0f;

	/** Apakah koin bobbing naik-turun? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coin Settings")
	bool bEnableBobbing = true;

	/** Amplitude bobbing */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coin Settings", meta = (EditCondition = "bEnableBobbing"))
	float BobbingAmplitude = 20.0f;

	/** Kecepatan bobbing */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coin Settings", meta = (EditCondition = "bEnableBobbing"))
	float BobbingSpeed = 3.0f;

	/** Start Z position for bobbing */
	float StartZ = 0.0f;

	/** Time counter for bobbing animation */
	float TimeCounter = 0.0f;

	// ==================== FUNCTIONS ====================
	/** Called when player overlaps with this coin */
	UFUNCTION()
	void OnPlayerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	/** Collect this coin */
	UFUNCTION(BlueprintCallable, Category = "Coin")
	void Collect();
};
