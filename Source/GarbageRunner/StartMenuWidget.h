// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "StartMenuWidget.generated.h"

class UTextBlock;
class UButton;

/**
 * Start Menu Widget yang muncul pertama kali saat game dibuka
 */
UCLASS()
class GARBAGERUNNER_API UStartMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// ==================== UI BINDINGS ====================
	/** Text judul game */
	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* TitleText;

	/** Button untuk mulai game */
	UPROPERTY(meta = (BindWidgetOptional))
	UButton* PlayButton;

	/** Text di Play Button (optional) */
	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* PlayButtonText;

protected:
	virtual void NativeConstruct() override;

	/** Called when Play button is clicked */
	UFUNCTION()
	void OnPlayClicked();
};
