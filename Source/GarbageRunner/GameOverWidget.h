// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameOverWidget.generated.h"

class UTextBlock;
class UButton;

/**
 * Game Over Widget yang muncul saat player mati
 */
UCLASS()
class GARBAGERUNNER_API UGameOverWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// ==================== UI BINDINGS ====================
	/** Text "GAME OVER" */
	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* GameOverText;

	/** Text untuk menampilkan final score */
	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* FinalScoreText;

	/** Text untuk menampilkan final distance */
	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* FinalDistanceText;

	/** Text untuk menampilkan coins collected */
	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* FinalCoinsText;

	/** Button untuk restart game */
	UPROPERTY(meta = (BindWidgetOptional))
	UButton* RestartButton;

	// ==================== FUNCTIONS ====================
	/** Setup widget dengan final stats */
	UFUNCTION(BlueprintCallable, Category = "Game Over")
	void SetupGameOver(int32 FinalScore, float FinalDistance, int32 FinalCoins);

protected:
	virtual void NativeConstruct() override;

	/** Called when Restart button is clicked */
	UFUNCTION()
	void OnRestartClicked();
};
