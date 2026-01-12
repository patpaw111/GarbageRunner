// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GarbageRunnerGameMode.generated.h"

class ARunnerCharacter;
class URunnerHUD;
class UGameOverWidget;
class UStartMenuWidget;
class UUserWidget;

UCLASS()
class GARBAGERUNNER_API AGarbageRunnerGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AGarbageRunnerGameMode();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// ==================== GAME STATE ====================
	/** Is the game currently running? */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game State")
	bool bIsGameRunning = false;

	/** Is the game over? */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game State")
	bool bIsGameOver = false;

	/** Is showing start menu? */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game State")
	bool bShowStartMenu = true;

	/** Reference to the player character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game State")
	ARunnerCharacter* PlayerCharacter;

	// ==================== UI WIDGET CLASSES ====================
	/** Class untuk HUD Widget */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> HUDWidgetClass;

	/** Class untuk Game Over Widget */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> GameOverWidgetClass;

	/** Class untuk Start Menu Widget */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> StartMenuWidgetClass;

	// ==================== UI WIDGET INSTANCES ====================
	/** Instance HUD Widget */
	UPROPERTY()
	URunnerHUD* HUDWidget;

	/** Instance Game Over Widget */
	UPROPERTY()
	UGameOverWidget* GameOverWidgetInstance;

	/** Instance Start Menu Widget */
	UPROPERTY()
	UStartMenuWidget* StartMenuWidgetInstance;

	// ==================== DIFFICULTY SETTINGS ====================
	/** Base run speed */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Difficulty")
	float BaseRunSpeed = 1500.0f;

	/** Speed increase per 1000 meters */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Difficulty")
	float SpeedIncreasePerKm = 100.0f;

	/** Maximum run speed */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Difficulty")
	float MaxRunSpeed = 3000.0f;

	// ==================== FUNCTIONS ====================
public:
	/** Start the game */
	UFUNCTION(BlueprintCallable, Category = "Game")
	void StartGame();

	/** End the game (game over) */
	UFUNCTION(BlueprintCallable, Category = "Game")
	void EndGame();

	/** Restart the game */
	UFUNCTION(BlueprintCallable, Category = "Game")
	void RestartGame();

	/** Get current score */
	UFUNCTION(BlueprintPure, Category = "Game")
	int32 GetCurrentScore() const;

	/** Get distance traveled */
	UFUNCTION(BlueprintPure, Category = "Game")
	float GetDistanceTraveled() const;

	/** Get coins collected */
	UFUNCTION(BlueprintPure, Category = "Game")
	int32 GetCoinsCollected() const;

	/** Check if game is over */
	UFUNCTION(BlueprintPure, Category = "Game")
	bool IsGameOver() const { return bIsGameOver; }

protected:
	/** Update game difficulty based on distance */
	void UpdateDifficulty();

	/** Show Start Menu UI */
	void ShowStartMenu();

	/** Hide Start Menu UI */
	void HideStartMenu();

	/** Show HUD UI */
	void ShowHUD();

	/** Hide HUD UI */
	void HideHUD();

	/** Show Game Over UI */
	void ShowGameOver();

	/** Hide Game Over UI */
	void HideGameOver();
};
