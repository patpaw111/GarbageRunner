// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "RunnerCharacter.generated.h"

class UInputMappingContext;
class UInputAction;
class USpringArmComponent;
class UCameraComponent;

UCLASS()
class GARBAGERUNNER_API ARunnerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ARunnerCharacter();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// ==================== COMPONENTS ====================
protected:
	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera)
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera)
	UCameraComponent* FollowCamera;

	// ==================== INPUT ====================
	/** Input Mapping Context */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	UInputMappingContext* DefaultMappingContext;

	/** Move Left Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	UInputAction* MoveLeftAction;

	/** Move Right Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	UInputAction* MoveRightAction;

	/** Jump Input Action (IA_JumpRunner) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	UInputAction* JumpRunnerAction;

	// ==================== MOVEMENT SETTINGS ====================
	/** Speed karakter berlari ke depan */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Runner|Movement")
	float RunSpeed = 1500.0f;

	/** Kecepatan interpolasi pindah lane */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Runner|Movement")
	float LaneSwitchSpeed = 10.0f;

	/** Jarak antar lane */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Runner|Movement")
	float LaneDistance = 300.0f;

	/** Tinggi lompatan */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Runner|Movement")
	float JumpHeight = 600.0f;

	// ==================== LANE SYSTEM ====================
	/** Current lane: -1 (kiri), 0 (tengah), 1 (kanan) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Runner|Lane")
	int32 CurrentLane = 0;

	/** Target Y position berdasarkan lane */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Runner|Lane")
	float TargetLanePosition = 0.0f;

	// ==================== GAME STATE ====================
	/** Apakah game sudah dimulai (karakter boleh berlari) */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Runner|State")
	bool bCanRun = false;

	/** Apakah karakter sudah mati */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Runner|State")
	bool bIsDead = false;

	/** Score player */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Runner|State")
	int32 Score = 0;

	/** Coins collected */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Runner|State")
	int32 CoinsCollected = 0;

	/** Distance traveled */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Runner|State")
	float DistanceTraveled = 0.0f;

	/** Starting X position untuk menghitung distance */
	float StartingXPosition = 0.0f;

	// ==================== INPUT FUNCTIONS ====================
	/** Called for movement left input */
	void OnMoveLeft(const FInputActionValue& Value);

	/** Called for movement right input */
	void OnMoveRight(const FInputActionValue& Value);

	/** Called for jumping */
	void OnJump(const FInputActionValue& Value);

	// ==================== GAME FUNCTIONS ====================
public:
	/** Tambah score */
	UFUNCTION(BlueprintCallable, Category = "Runner")
	void AddScore(int32 Amount);

	/** Tambah coin */
	UFUNCTION(BlueprintCallable, Category = "Runner")
	void AddCoin(int32 Amount = 1);

	/** Dipanggil ketika player mati */
	UFUNCTION(BlueprintCallable, Category = "Runner")
	void Die();

	/** Get current score */
	UFUNCTION(BlueprintPure, Category = "Runner")
	int32 GetScore() const { return Score; }

	/** Get coins collected */
	UFUNCTION(BlueprintPure, Category = "Runner")
	int32 GetCoinsCollected() const { return CoinsCollected; }

	/** Get distance traveled */
	UFUNCTION(BlueprintPure, Category = "Runner")
	float GetDistanceTraveled() const { return DistanceTraveled; }

	/** Check if player is dead */
	UFUNCTION(BlueprintPure, Category = "Runner")
	bool IsDead() const { return bIsDead; }

	/** Start running - dipanggil saat game dimulai */
	UFUNCTION(BlueprintCallable, Category = "Runner")
	void StartRunning() { bCanRun = true; }

private:
	/** Update lane position smoothly */
	void UpdateLanePosition(float DeltaTime);

	/** Update distance and score */
	void UpdateDistanceScore();
};
