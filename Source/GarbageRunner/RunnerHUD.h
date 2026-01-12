// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RunnerHUD.generated.h"

class UTextBlock;

/**
 * HUD Widget yang menampilkan score, coins, dan distance saat gameplay
 */
UCLASS()
class GARBAGERUNNER_API URunnerHUD : public UUserWidget
{
	GENERATED_BODY()

public:
	// ==================== UI BINDINGS ====================
	// Gunakan BindWidgetOptional agar tidak wajib
	/** Text untuk menampilkan jumlah coin */
	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* CoinText;

	/** Text untuk menampilkan score */
	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* ScoreText;

	/** Text untuk menampilkan distance */
	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* DistanceText;

	// ==================== FUNCTIONS ====================
	/** Update tampilan coin */
	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateCoinDisplay(int32 Coins);

	/** Update tampilan score */
	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateScoreDisplay(int32 Score);

	/** Update tampilan distance */
	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateDistanceDisplay(float Distance);

	/** Update semua display sekaligus */
	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateAllDisplays(int32 Coins, int32 Score, float Distance);

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
